#include <stdio.h>
#include <fftw3.h>
#include <math.h>

#include "fft.h"


void analisarFFTJanela(Audio *audio, int tamanhoJanela)
{
    double *entrada =
        fftw_malloc(sizeof(double) * tamanhoJanela);


    fftw_complex *saida =
        fftw_malloc(sizeof(fftw_complex) * tamanhoJanela);



    fftw_plan plano =
        fftw_plan_dft_r2c_1d(
            tamanhoJanela,
            entrada,
            saida,
            FFTW_ESTIMATE
        );



    sf_count_t total =
        audio->info.frames *
        audio->info.channels;



    int numeroJanelas =
        total / tamanhoJanela;



    printf("\n===== FFT FREQUENCIA DOMINANTE =====\n");

    printf("Tamanho janela: %d\n",
           tamanhoJanela);



    for(int janela = 0;
        janela < numeroJanelas && janela < 5;
        janela++)
    {

        for(int i = 0; i < tamanhoJanela; i++)
        {
            entrada[i] =
                audio->amostras[
                    janela * tamanhoJanela + i
                ];
        }



        fftw_execute(plano);



        double maiorMagnitude = 0;

        int indiceMaior = 0;



        /*
            Procura maior frequência
        */

        for(int i = 17; i < tamanhoJanela / 2; i++)
        {
            double magnitude =
                sqrt(
                    saida[i][0] * saida[i][0] +
                    saida[i][1] * saida[i][1]
                );



            if(magnitude > maiorMagnitude)
            {
                maiorMagnitude = magnitude;

                indiceMaior = i;
            }
        }



        double frequencia =
            (double)indiceMaior *
            audio->info.samplerate /
            tamanhoJanela;



        printf("\nJanela %d\n",
               janela + 1);


        printf("Frequencia dominante: %.2f Hz\n",
               frequencia);


        printf("Magnitude: %.2f\n",
               maiorMagnitude);
    }



    fftw_destroy_plan(plano);

    fftw_free(entrada);

    fftw_free(saida);
}