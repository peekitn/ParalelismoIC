#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <fftw3.h>
#include <omp.h>

#include "ruido_openmp.h"
#include "ruido.h"

extern double ruido[TAMANHO_JANELA/2];

void reduzirRuidoOpenMP(Audio *audio, int threads)
{
    sf_count_t total = audio->info.frames * audio->info.channels;
    int passo = TAMANHO_JANELA / 2;

    double *resultado = calloc(total, sizeof(double));
    double *peso = calloc(total, sizeof(double));

    omp_set_num_threads(threads);

    /*printf("\n===== REDUCAO COM OVERLAP (OPENMP - %d THREADS) =====\n", threads);*/

    #pragma omp parallel
    {
        double entrada[TAMANHO_JANELA];
        fftw_complex espectro[TAMANHO_JANELA];
        double saida[TAMANHO_JANELA];
        
        fftw_plan fft;
        fftw_plan ifft;

        #pragma omp critical
        {
            fft = fftw_plan_dft_r2c_1d(TAMANHO_JANELA, entrada, espectro, FFTW_ESTIMATE);
            ifft = fftw_plan_dft_c2r_1d(TAMANHO_JANELA, espectro, saida, FFTW_ESTIMATE);
        }

        // CORREÇÃO AQUI: A variável 'inicio' está isolada no lado esquerdo da comparação
        #pragma omp for
        for(sf_count_t inicio = 0; inicio <= total - TAMANHO_JANELA; inicio += passo)
        {
            for(int i = 0; i < TAMANHO_JANELA; i++)
            {
                double hann = 0.5 * (1 - cos(2 * M_PI * i / (TAMANHO_JANELA - 1)));
                entrada[i] = audio->amostras[inicio + i] * hann;
            }

            fftw_execute(fft);

            for(int i = 0; i < TAMANHO_JANELA / 2; i++)
            {
                double magnitude = sqrt(espectro[i][0] * espectro[i][0] + espectro[i][1] * espectro[i][1]);
                double nova = magnitude - ruido[i];
                
                if(nova < (magnitude * 0.1)) 
{
    nova = magnitude * 0.1; 
}
                    
                double fase = atan2(espectro[i][1], espectro[i][0]);
                
                espectro[i][0] = nova * cos(fase);
                espectro[i][1] = nova * sin(fase);
            }

            fftw_execute(ifft);

            for(int i = 0; i < TAMANHO_JANELA; i++)
            {
                double hann = 0.5 * (1 - cos(2 * M_PI * i / (TAMANHO_JANELA - 1)));
                double valor_calculado = (saida[i] / TAMANHO_JANELA) * hann;

                #pragma omp atomic
                resultado[inicio + i] += valor_calculado;

                #pragma omp atomic
                peso[inicio + i] += hann;
            }
        }

        #pragma omp critical
        {
            fftw_destroy_plan(fft);
            fftw_destroy_plan(ifft);
        }
    }

    #pragma omp parallel for
    for(sf_count_t i = 0; i < total; i++)
    {
        if(peso[i] > 0)
        {
            int valor = resultado[i] / peso[i];
            
            if(valor > 32767) valor = 32767;
            if(valor < -32768) valor = -32768;
            
            audio->amostras[i] = valor;
        }
    }

    free(resultado);
    free(peso);
}