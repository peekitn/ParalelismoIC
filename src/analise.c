#include <stdio.h>

#include "analise.h"


float calcularDuracao(Audio *audio)
{
    return (float)audio->info.frames /
           audio->info.samplerate;
}



void mostrarAmostras(Audio *audio, int quantidade)
{
    printf("\nPrimeiras %d amostras:\n", quantidade);


    for(int i = 0; i < quantidade; i++)
    {
        printf("Amostra %d: %d\n",
               i + 1,
               audio->amostras[i]);
    }
}



int exportarCSV(Audio *audio, const char *arquivo)
{
    FILE *csv = fopen(arquivo, "w");


    if(csv == NULL)
        return 0;


    fprintf(csv, "indice,amostra\n");


    sf_count_t total =
        audio->info.frames *
        audio->info.channels;


    for(sf_count_t i = 0; i < total; i++)
    {
        fprintf(csv,
                "%lld,%d\n",
                (long long)i,
                audio->amostras[i]);
    }


    fclose(csv);


    return 1;
}