#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <cuda_runtime.h>
#include <cufft.h>
#include "logger.h"
#include "ruido_cuda.h"
#include "ruido.h"  

extern double ruido[TAMANHO_JANELA/2];

// Kernel 1: Aplica a janela de Hann
__global__ void aplicarJanelaHann(double *entrada, short *amostras, int inicio, int tamanhoJanela) 
{
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < tamanhoJanela) 
    {
        double hann = 0.5 * (1.0 - cos(2.0 * M_PI * i / (tamanhoJanela - 1)));
        entrada[i] = amostras[inicio + i] * hann;
    }
}

// Kernel 2: Subtração espectral no domínio da frequência
__global__ void subtracaoEspectral(cufftDoubleComplex *espectro, double *d_ruido, int tamanhoJanela) 
{
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    int metade = tamanhoJanela / 2;

    if (i < metade) 
    {
        double mag = sqrt(espectro[i].x * espectro[i].x + espectro[i].y * espectro[i].y);
        double nova = mag - d_ruido[i];
        
        if(nova < (mag * 0.1)) 
        {
            nova = mag * 0.1; 
        }

        double fase = atan2(espectro[i].y, espectro[i].x);
        
        espectro[i].x = nova * cos(fase);
        espectro[i].y = nova * sin(fase);
    }
}

// Kernel 3: Reconstrução Overlap-Add
__global__ void overlapAdd(double *saida, double *resultado, double *peso, int inicio, int tamanhoJanela) 
{
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < tamanhoJanela) 
    {
        double hann = 0.5 * (1.0 - cos(2.0 * M_PI * i / (tamanhoJanela - 1)));
        double valor = (saida[i] / tamanhoJanela) * hann;

        atomicAdd(&resultado[inicio + i], valor);
        atomicAdd(&peso[inicio + i], hann);
    }
}

// Kernel 4: Normalização do áudio final
__global__ void normalizarCUDA(double *resultado, double *peso, short *amostras, int total) 
{
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < total) 
    {
        if (peso[i] > 0.0) 
        {
            int valor = resultado[i] / peso[i];
            
            if (valor > 32767) valor = 32767;
            if (valor < -32768) valor = -32768;
            
            amostras[i] = valor;
        }
    }
}

void reduzirRuidoCUDA(Audio *audio, int threadsPorBloco)
{
    int total = audio->info.frames * audio->info.channels;
    int passo = TAMANHO_JANELA / 2;

    printf("\n===== REDUCAO COM OVERLAP (CUDA) =====\n");

    // 1. Criar eventos para medição (CUDA Events)
    cudaEvent_t start_pci, stop_pci, start_kernels, stop_kernels;
    cudaEventCreate(&start_pci); cudaEventCreate(&stop_pci);
    cudaEventCreate(&start_kernels); cudaEventCreate(&stop_kernels);

    short *d_amostras;
    double *d_ruido, *d_resultado, *d_peso, *d_entrada, *d_saida;
    cufftDoubleComplex *d_espectro;

    // Alocação
    cudaMalloc((void**)&d_amostras, total * sizeof(short));
    cudaMalloc((void**)&d_ruido, (TAMANHO_JANELA / 2) * sizeof(double));
    cudaMalloc((void**)&d_resultado, total * sizeof(double));
    cudaMalloc((void**)&d_peso, total * sizeof(double));
    cudaMalloc((void**)&d_entrada, TAMANHO_JANELA * sizeof(double));
    cudaMalloc((void**)&d_saida, TAMANHO_JANELA * sizeof(double));
    cudaMalloc((void**)&d_espectro, TAMANHO_JANELA * sizeof(cufftDoubleComplex));

    cudaMemset(d_resultado, 0, total * sizeof(double));
    cudaMemset(d_peso, 0, total * sizeof(double));

    // --- MEDIÇÃO: Transferência PCI (Host -> Device) ---
    cudaEventRecord(start_pci, 0);
    cudaMemcpy(d_amostras, audio->amostras, total * sizeof(short), cudaMemcpyHostToDevice);
    cudaMemcpy(d_ruido, ruido, (TAMANHO_JANELA / 2) * sizeof(double), cudaMemcpyHostToDevice);
    cudaEventRecord(stop_pci, 0);
    cudaEventSynchronize(stop_pci);

    cufftHandle planoFoward, planoInverse;
    cufftPlan1d(&planoFoward, TAMANHO_JANELA, CUFFT_D2Z, 1);
    cufftPlan1d(&planoInverse, TAMANHO_JANELA, CUFFT_Z2D, 1);

    int blocosJanela = (TAMANHO_JANELA + threadsPorBloco - 1) / threadsPorBloco;
    int blocosMetade = ((TAMANHO_JANELA / 2) + threadsPorBloco - 1) / threadsPorBloco;
    int blocosTotal = (total + threadsPorBloco - 1) / threadsPorBloco;

    // --- MEDIÇÃO: Processamento (Kernels + cuFFT) ---
    cudaEventRecord(start_kernels, 0);
    for (int inicio = 0; inicio <= total - TAMANHO_JANELA; inicio += passo) 
    {
        aplicarJanelaHann<<<blocosJanela, threadsPorBloco>>>(d_entrada, d_amostras, inicio, TAMANHO_JANELA);
        cufftExecD2Z(planoFoward, d_entrada, d_espectro);
        subtracaoEspectral<<<blocosMetade, threadsPorBloco>>>(d_espectro, d_ruido, TAMANHO_JANELA);
        cufftExecZ2D(planoInverse, d_espectro, d_saida);
        overlapAdd<<<blocosJanela, threadsPorBloco>>>(d_saida, d_resultado, d_peso, inicio, TAMANHO_JANELA);
    }
    normalizarCUDA<<<blocosTotal, threadsPorBloco>>>(d_resultado, d_peso, d_amostras, total);
    cudaEventRecord(stop_kernels, 0);
    cudaEventSynchronize(stop_kernels);

    // --- Cálculo dos Tempos ---
    float pci_ms, kernels_ms;
    cudaEventElapsedTime(&pci_ms, start_pci, stop_pci);
    cudaEventElapsedTime(&kernels_ms, start_kernels, stop_kernels);

    // Salvar no CSV (Caminho e variáveis do seu projeto)
    append_profiling_data("resultados/benchmark.csv", "audio_input.wav", total, threadsPorBloco, (double)kernels_ms/1000.0, (double)pci_ms/1000.0);

    // Traz o áudio de volta
    cudaMemcpy(audio->amostras, d_amostras, total * sizeof(short), cudaMemcpyDeviceToHost);

    // Limpeza
    cudaEventDestroy(start_pci); cudaEventDestroy(stop_pci);
    cudaEventDestroy(start_kernels); cudaEventDestroy(stop_kernels);
    cufftDestroy(planoFoward); cufftDestroy(planoInverse);
    cudaFree(d_amostras); cudaFree(d_ruido); cudaFree(d_resultado);
    cudaFree(d_peso); cudaFree(d_entrada); cudaFree(d_saida);
    cudaFree(d_espectro);
}