#include <stdio.h>
#include "benchmark_cuda.h"
#include "benchmark_openmp.h"
#include "ruido_openmp.h"
#include "benchmark.h"
#include "ruido.h"

#include "ifft.h"
#include "filtro.h"
#include "fft.h"
#include "audio.h"
#include "processamento.h"
#include "analise.h"

#define ARQUIVO "audio/sp11-restaurant-sn0_gmBvEzXT.wav"

int main()
{

    /*
        ==========================
        PROCESSAMENTO NORMAL
        ==========================
    */

    Audio *audio = carregarAudio(ARQUIVO);

    if(audio == NULL)
    {
        printf("Erro ao carregar audio!\n");
        return 1;
    }

    printf("\n===== INFORMACOES DO AUDIO =====\n");

    imprimirInformacoes(audio);

    printf("Pico antes: %d\n", encontrarPico(audio));

    printf("Duracao: %.2f segundos\n", calcularDuracao(audio));

    mostrarAmostras(audio,10);

    /*
        FFT
    */

    analisarFFTJanela(audio,4096);

    analisarBancoFiltros(audio);

    /*
        Reducao de ruido
    */

    estimarRuido(audio);

    reduzirRuidoOverlap(audio);

    salvarAudio(
        "audio/saida_sem_ruido.wav",
        audio
    );

    reconstruirAudioIFFT(audio);

    exportarCSV(
        audio,
        "resultados/audio.csv"
    );

    printf("\n===== PROCESSAMENTO =====\n");

    aumentarVolume(audio,1.5f);

    printf("Pico depois: %d\n", encontrarPico(audio));

    salvarAudio(
        "audio/saida.wav",
        audio
    );

    destruirAudio(audio);

    /*
        ==========================
        BENCHMARK SEQUENCIAL
        ==========================
    */

    printf("\n===== BENCHMARK SEQUENCIAL =====\n");

    executarBenchmark(ARQUIVO);


    /*
        ==========================
        BENCHMARK OPENMP
        ==========================
    */

    printf("\n===== BENCHMARK OPENMP =====\n");

    printf("Threads\tTempo\tSpeedup\tEficiencia\n");

    int threads[] = { 1, 2, 4, 8, 16 };

    double tempo1 = medirTempoOpenMP(ARQUIVO, 1);

    printf("1\t%.6f\t1.00\t100%%\n", tempo1);

    for(int i = 1; i < 5; i++)
    {
        double tempo = medirTempoOpenMP(ARQUIVO, threads[i]);

        double speedup = tempo1 / tempo;

        double eficiencia = (speedup / threads[i]) * 100;

        printf(
            "%d\t%.6f\t%.2f\t%.2f%%\n",
            threads[i],
            tempo,
            speedup,
            eficiencia
        );
    }

     executarBenchmarkCUDA("audio/sp11-restaurant-sn0_gmBvEzXT.wav"); // Ou o nome do arquivo que você estiver usando
	
    return 0;
}   
