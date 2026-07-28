#include <stdio.h>
#include <stdlib.h>
#include <omp.h> // Usado para manter a exata mesma metrica de tempo do OpenMP

#include "benchmark_cuda.h"
#include "ruido_cuda.h"
#include "ruido.h"
#include "audio.h"

void executarBenchmarkCUDA(char *arquivo)
{
    Audio *audio = carregarAudio(arquivo);
    if(audio == NULL)
    {
        printf("Erro ao carregar audio\n");
        return;
    }

    // Estima o ruido antes de cronometrar
    estimarRuido(audio);

    int repeticoes = 20;
    double inicio = omp_get_wtime();

    for(int i = 0; i < repeticoes; i++)
    {
        reduzirRuidoCUDA(audio, 256);
    }

    double fim = omp_get_wtime();
    double tempoMedio = (fim - inicio) / repeticoes;

    printf("\n===== BENCHMARK CUDA =====\n");
    printf("Tempo medio (GPU): %.6f segundos\n\n", tempoMedio);

    destruirAudio(audio);
}
