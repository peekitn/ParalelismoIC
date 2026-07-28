#include <stdio.h>
#include <fftw3.h>
#include <math.h>

#include "filtro.h"


void analisarBancoFiltros(Audio *audio)
{

    int tamanhoJanela = 4096;


    double *entrada =
        fftw_malloc(sizeof(double) *
                    tamanhoJanela);



    fftw_complex *saida =
        fftw_malloc(sizeof(fftw_complex) *
                    tamanhoJanela);



    fftw_plan plano =
        fftw_plan_dft_r2c_1d(
            tamanhoJanela,
            entrada,
            saida,
            FFTW_ESTIMATE
        );



    for(int i = 0; i < tamanhoJanela; i++)
    {
        entrada[i] =
            audio->amostras[i];
    }



    fftw_execute(plano);



    printf("\n===== BANCO DE FILTROS =====\n");



    /*
        Bandas aproximadas
    */

    int bandas[][2] =
    {
        {250,500},
        {500,1000},
        {1000,2000},
        {2000,4000},
        {4000,8000}
    };


    int quantidade =
        sizeof(bandas) /
        sizeof(bandas[0]);



    for(int b = 0;
        b < quantidade;
        b++)
    {

        double energia = 0;



        for(int i = 0;
            i < tamanhoJanela / 2;
            i++)
        {

            double frequencia =
                (double)i *
                audio->info.samplerate /
                tamanhoJanela;



            if(frequencia >= bandas[b][0] &&
               frequencia < bandas[b][1])
            {

                double magnitude =
                    sqrt(
                        saida[i][0] *
                        saida[i][0] +

                        saida[i][1] *
                        saida[i][1]
                    );


                energia += magnitude;
            }
        }



        printf(
        "Banda %d-%d Hz : %.2f\n",
        bandas[b][0],
        bandas[b][1],
        energia
        );

    }



    fftw_destroy_plan(plano);

    fftw_free(entrada);

    fftw_free(saida);

}
