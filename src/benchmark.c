#include <stdio.h>
#include <time.h>
#include <string.h>
#include <sys/resource.h>

#include "audio.h"
#include "ruido.h"
#include "benchmark.h"

long obterMemoria()
{
    FILE *arquivo;
    char linha[256];
    long memoria = 0;

    arquivo = fopen("/proc/self/status", "r");

    if(arquivo == NULL)
        return 0;

    while(fgets(linha, sizeof(linha), arquivo))
    {
        if(strncmp(linha, "VmRSS:", 6) == 0)
        {
            sscanf(linha, "VmRSS: %ld", &memoria);
            break;
        }
    }

    fclose(arquivo);
    return memoria;
}

void executarBenchmark(char *arquivo)
{
    printf("\n===== BENCHMARK =====\n");

    clock_t inicio;
    clock_t fim;
    struct rusage inicioCPU;
    struct rusage fimCPU;
    long memoriaInicial;
    long memoriaFinal;

    memoriaInicial = obterMemoria();

    // 1. Carrega o audio e estima o ruido ANTES de iniciar os cronometros
    Audio *audio = carregarAudio(arquivo);

    if(audio == NULL)
    {
        printf("Erro carregando audio\n");
        return;
    }

    estimarRuido(audio);

    // 2. Inicia a contagem do tempo apenas para o algoritmo de reducao
    getrusage(RUSAGE_SELF, &inicioCPU);
    inicio = clock();

    reduzirRuidoOverlap(audio);

    fim = clock();
    getrusage(RUSAGE_SELF, &fimCPU);

    memoriaFinal = obterMemoria();

    double tempo = ((double)(fim - inicio)) / CLOCKS_PER_SEC;

    double cpu = (fimCPU.ru_utime.tv_sec - inicioCPU.ru_utime.tv_sec) +
                 ((fimCPU.ru_utime.tv_usec - inicioCPU.ru_utime.tv_usec) / 1000000.0);

    printf("\nArquivo: %s\n", arquivo);
    printf("Tempo total: %.6f segundos\n", tempo); // Aumentado para 6 casas decimais
    printf("CPU utilizada: %.6f segundos\n", cpu);
    printf("Memoria inicial: %ld KB\n", memoriaInicial);
    printf("Memoria final: %ld KB\n", memoriaFinal);
    printf("Memoria usada: %ld KB\n", memoriaFinal - memoriaInicial);

    destruirAudio(audio);
}

double medirTempoSequencial(Audio *audio)
{
    clock_t inicio;
    clock_t fim;
    int repeticoes = 20;

    // Estima o ruido antes do loop de medicao
    estimarRuido(audio);

    inicio = clock();

    // Repete 20 vezes para igualar a precisao do benchmark OpenMP
    for(int i = 0; i < repeticoes; i++)
    {
        reduzirRuidoOverlap(audio);
    }

    fim = clock();

    // Retorna a media de tempo de uma execucao
    return ((double)(fim - inicio) / CLOCKS_PER_SEC) / repeticoes;
}