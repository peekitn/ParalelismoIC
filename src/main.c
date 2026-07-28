#include <stdio.h>
#include "benchmark_cuda.h"
#include "benchmark_openmp.h"
#include "ruido_openmp.h"
#include "benchmark.h"
#include "ruido.h"
#include <stdlib.h>
#include "ifft.h"
#include "filtro.h"
#include "fft.h"
#include "audio.h"
#include "processamento.h"
#include "analise.h"
#include "ruido_cuda.h"

#define ARQUIVO "audio/sp11-restaurant-sn0_gmBvEzXT.wav"

int main(int argc, char *argv[])
{

    /*
        ==========================
        PROCESSAMENTO NORMAL
        ==========================
    */

    Audio *audio = carregarAudio(ARQUIVO);

    if(audio == NULL)
    {
        printf("Erro ao carregar audio!\n");
        return 1;
    }

    printf("\n===== INFORMACOES DO AUDIO =====\n");

    imprimirInformacoes(audio);

    printf("Pico antes: %d\n", encontrarPico(audio));

    printf("Duracao: %.2f segundos\n", calcularDuracao(audio));

    mostrarAmostras(audio,10);

    /*
        FFT
    */

    analisarFFTJanela(audio,4096);

    analisarBancoFiltros(audio);

    /*
        Reducao de ruido
    */

    estimarRuido(audio);

    reduzirRuidoOverlap(audio);

    salvarAudio(
        "audio/saida_sem_ruido.wav",
        audio
    );

    reconstruirAudioIFFT(audio);

    exportarCSV(
        audio,
        "resultados/audio.csv"
    );

    printf("\n===== PROCESSAMENTO =====\n");

    aumentarVolume(audio,1.5f);

    printf("Pico depois: %d\n", encontrarPico(audio));

    salvarAudio(
        "audio/saida.wav",
        audio
    );


    /*
        ==========================
        BENCHMARK SEQUENCIAL
        ==========================
    */

    printf("\n===== BENCHMARK SEQUENCIAL =====\n");

    executarBenchmark(ARQUIVO);


    /*
        ==========================
        BENCHMARK OPENMP
        ==========================
    */

    printf("\n===== BENCHMARK OPENMP =====\n");

    printf("Threads\tTempo\tSpeedup\tEficiencia\n");

    int threads[] = { 1, 2, 4, 8, 16 };
    int num_tests = 5;

    double tempo1 = medirTempoOpenMP(ARQUIVO, 1);

    printf("1\t%.6f\t1.00\t100%%\n", tempo1);

    for(int i = 1; i < num_tests; i++)
    {
        int threads_atuais = threads[i];
        double tempo = medirTempoOpenMP(ARQUIVO, threads_atuais);
        double speedup = tempo1 / tempo;
        double eficiencia = (speedup / threads_atuais) * 100;

        printf("%d\t%.6f\t%.2f\t%.2f%%\n", threads_atuais, tempo, speedup, eficiencia);
    }
/*
        BENCHMARK CUDA
    */
    // Pega o valor do argumento ou usa 256 como padrão
    int threads_cuda = (argc > 1) ? atoi(argv[1]) : 256; 
    
    printf("\nRodando CUDA com %d threads...\n", threads_cuda);
    
    // Certifique-se de que sua função executeBenchmarkCUDA aceite o parâmetro de threads
    executarBenchmarkCUDA(ARQUIVO); 
    
    // Chama sua função corrigida
    reduzirRuidoCUDA(audio, threads_cuda);

    destruirAudio(audio);
    return 0;
}