#include <limits.h>

#include "processamento.h"


void aumentarVolume(Audio *audio, float ganho)
{
    sf_count_t total =
        audio->info.frames *
        audio->info.channels;


    for(sf_count_t i = 0; i < total; i++)
    {
        int valor =
            (int)(audio->amostras[i] * ganho);


        if(valor > SHRT_MAX)
            valor = SHRT_MAX;


        if(valor < SHRT_MIN)
            valor = SHRT_MIN;


        audio->amostras[i] = (short)valor;
    }
}



short encontrarPico(Audio *audio)
{
    sf_count_t total =
        audio->info.frames *
        audio->info.channels;


    short maior = 0;


    for(sf_count_t i = 0; i < total; i++)
    {
        short valor = audio->amostras[i];


        if(valor < 0)
            valor = -valor;


        if(valor > maior)
            maior = valor;
    }


    return maior;
}