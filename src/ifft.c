#include <stdio.h>
#include <fftw3.h>

#include "ifft.h"


void reconstruirAudioIFFT(Audio *audio)
{

    
    
    int tamanhoJanela = 4096;


    double *entrada =
        fftw_malloc(sizeof(double) *
                    tamanhoJanela);


    fftw_complex *espectro =
        fftw_malloc(sizeof(fftw_complex) *
                    tamanhoJanela);



    double *saida =
        fftw_malloc(sizeof(double) *
                    tamanhoJanela);



    fftw_plan fft =
        fftw_plan_dft_r2c_1d(
            tamanhoJanela,
            entrada,
            espectro,
            FFTW_ESTIMATE
        );



    fftw_plan ifft =
        fftw_plan_dft_c2r_1d(
            tamanhoJanela,
            espectro,
            saida,
            FFTW_ESTIMATE
        );



    /*
        Copia primeira janela do áudio
    */

    for(int i = 0; i < tamanhoJanela; i++)
    {
        entrada[i] =
            audio->amostras[i];
    }



    /*
        FFT
    */

    fftw_execute(fft);



    /*
        IFFT
    */

    fftw_execute(ifft);



    printf("\n===== IFFT =====\n");


    printf("Primeiras amostras reconstruidas:\n");


    for(int i = 0; i < 10; i++)
    {
        short valor =
            saida[i] / tamanhoJanela;


        printf("%d ",
               valor);
    }


    printf("\n");

   printf("Comparacao primeira janela:\n");

for(int i = 0; i < 10; i++)
{
    printf("Original: %d | IFFT: %.0f\n",
           audio->amostras[i],
           saida[i] / tamanhoJanela);
}


    fftw_destroy_plan(fft);

    fftw_destroy_plan(ifft);


    fftw_free(entrada);

    fftw_free(espectro);

    fftw_free(saida);

}
