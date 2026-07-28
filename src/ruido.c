#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <fftw3.h>

#include "ruido.h"


double ruido[TAMANHO_JANELA/2];



void estimarRuido(Audio *audio)
{
    double *entrada =
        fftw_malloc(sizeof(double) *
                    TAMANHO_JANELA);


    fftw_complex *espectro =
        fftw_malloc(sizeof(fftw_complex) *
                    TAMANHO_JANELA);



    fftw_plan plano =
        fftw_plan_dft_r2c_1d(
            TAMANHO_JANELA,
            entrada,
            espectro,
            FFTW_ESTIMATE
        );



    int inicio_ruido = 44100; 

    for(int i = 0;
        i < TAMANHO_JANELA;
        i++)
    {
        entrada[i] =
            audio->amostras[inicio_ruido + i];
    }



    fftw_execute(plano);


    for(int i = 0;
        i < TAMANHO_JANELA/2;
        i++)
    {

        ruido[i] =
            sqrt(
                espectro[i][0] *
                espectro[i][0]
                +
                espectro[i][1] *
                espectro[i][1]
            );

    }


    printf("\nRuido estimado!\n");


    fftw_destroy_plan(plano);

    fftw_free(entrada);

    fftw_free(espectro);

}





void reduzirRuidoJanela(short *amostras)
{

    double entrada[TAMANHO_JANELA];


    fftw_complex espectro[TAMANHO_JANELA];

    double saida[TAMANHO_JANELA];



    fftw_plan fft =
        fftw_plan_dft_r2c_1d(
            TAMANHO_JANELA,
            entrada,
            espectro,
            FFTW_ESTIMATE);



    fftw_plan ifft =
        fftw_plan_dft_c2r_1d(
            TAMANHO_JANELA,
            espectro,
            saida,
            FFTW_ESTIMATE);



    for(int i=0;i<TAMANHO_JANELA;i++)
    {
        entrada[i]=amostras[i];
    }



    fftw_execute(fft);



    for(int i=0;
        i<TAMANHO_JANELA/2;
        i++)
    {

        double magnitude =
            sqrt(
                espectro[i][0] *
                espectro[i][0]
                +
                espectro[i][1] *
                espectro[i][1]
            );



        double nova =
            magnitude - ruido[i];



        if(nova < 0)
            nova = 0;



        double fase =
            atan2(
                espectro[i][1],
                espectro[i][0]
            );



        espectro[i][0] =
            nova*cos(fase);


        espectro[i][1] =
            nova*sin(fase);

    }



    fftw_execute(ifft);



    for(int i=0;i<TAMANHO_JANELA;i++)
    {

        int valor =
            saida[i] /
            TAMANHO_JANELA;



        if(valor > 32767)
            valor = 32767;


        if(valor < -32768)
            valor = -32768;



        amostras[i] =
            valor;

    }



    fftw_destroy_plan(fft);

    fftw_destroy_plan(ifft);

}





void reduzirRuidoPorJanelas(Audio *audio)
{


    sf_count_t total =
        audio->info.frames *
        audio->info.channels;



    printf("\n===== REDUCAO POR JANELAS =====\n");



    for(sf_count_t inicio = 0;
        inicio + TAMANHO_JANELA <= total;
        inicio += TAMANHO_JANELA)
    {


        reduzirRuidoJanela(
            &audio->amostras[inicio]
        );


    }



    printf("Audio inteiro processado!\n");

}

void reduzirRuidoOverlap(Audio *audio)
{

    sf_count_t total =
        audio->info.frames *
        audio->info.channels;


    int passo =
        TAMANHO_JANELA / 2;



    double *resultado =
        calloc(total, sizeof(double));


    double *peso =
        calloc(total, sizeof(double));



    printf("\n===== REDUCAO COM OVERLAP =====\n");



    for(sf_count_t inicio = 0;
        inicio + TAMANHO_JANELA <= total;
        inicio += passo)
    {


        double entrada[TAMANHO_JANELA];

        fftw_complex espectro[TAMANHO_JANELA];

        double saida[TAMANHO_JANELA];



        fftw_plan fft =
            fftw_plan_dft_r2c_1d(
                TAMANHO_JANELA,
                entrada,
                espectro,
                FFTW_ESTIMATE);



        fftw_plan ifft =
            fftw_plan_dft_c2r_1d(
                TAMANHO_JANELA,
                espectro,
                saida,
                FFTW_ESTIMATE);



        /*
            Janela de Hann + copia
        */

        for(int i=0;i<TAMANHO_JANELA;i++)
        {

            double hann =
                0.5 *
                (1 -
                cos(
                2*M_PI*i /
                (TAMANHO_JANELA-1)
                ));


            entrada[i] =
                audio->amostras[inicio+i]
                *
                hann;

        }



        fftw_execute(fft);



        /*
            Subtração espectral
        */

        for(int i=0;
            i<TAMANHO_JANELA/2;
            i++)
        {


            double magnitude =
                sqrt(
                espectro[i][0] *
                espectro[i][0]
                +
                espectro[i][1] *
                espectro[i][1]
                );



            double nova =
                magnitude - ruido[i];



            if(nova < (magnitude * 0.1)) 
{
    nova = magnitude * 0.1; 
}



            double fase =
                atan2(
                espectro[i][1],
                espectro[i][0]
                );



            espectro[i][0] =
                nova*cos(fase);


            espectro[i][1] =
                nova*sin(fase);

        }



        fftw_execute(ifft);



        /*
            Reconstrução com overlap-add
        */

        for(int i=0;i<TAMANHO_JANELA;i++)
        {

            double hann =
                0.5 *
                (1 -
                cos(
                2*M_PI*i /
                (TAMANHO_JANELA-1)
                ));



            resultado[inicio+i]
                +=
                (saida[i] /
                TAMANHO_JANELA)
                *
                hann;



            peso[inicio+i]
                += hann;

        }



        fftw_destroy_plan(fft);

        fftw_destroy_plan(ifft);

    }



    /*
        Normalização
    */

    for(sf_count_t i=0;i<total;i++)
    {

        if(peso[i] > 0)
        {

            int valor =
                resultado[i] /
                peso[i];


            if(valor > 32767)
                valor = 32767;


            if(valor < -32768)
                valor = -32768;



            audio->amostras[i] =
                valor;

        }

    }



    free(resultado);

    free(peso);



    printf("Processamento overlap concluido!\n");

}