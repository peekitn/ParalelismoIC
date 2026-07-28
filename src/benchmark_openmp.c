#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#include "benchmark_openmp.h"
#include "ruido_openmp.h"
#include "ruido.h" // Necessário para acessar o estimarRuido()
#include "audio.h"

void executarBenchmarkOpenMP(char *arquivo, int threads)
{
    omp_set_num_threads(threads);

    Audio *audio = carregarAudio(arquivo);
    if(audio == NULL)
    {
        printf("Erro ao carregar audio\n");
        return;
    }

    // Estima o ruido ANTES de comecar a contar o tempo
    estimarRuido(audio);

    double inicio = omp_get_wtime();
    
    reduzirRuidoOpenMP(audio, threads);
    
    double fim = omp_get_wtime();

    printf("%d\t%.6f segundos\n", threads, fim - inicio);

    destruirAudio(audio);
}

double medirTempoOpenMP(char *arquivo, int threads)
{
    omp_set_num_threads(threads);

    Audio *audio = carregarAudio(arquivo);
    if(audio == NULL)
    {
        printf("Erro ao carregar audio\n");
        return -1;
    }

    // Estima o ruido ANTES de comecar a contar o tempo
    estimarRuido(audio);

    int repeticoes = 20;

    double inicio = omp_get_wtime();

    for(int i = 0; i < repeticoes; i++)
    {
        reduzirRuidoOpenMP(audio, threads);
    }

    double fim = omp_get_wtime();

    destruirAudio(audio);

    return (fim - inicio) / repeticoes;
}