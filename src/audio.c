/* ETAPA 1 */

#include <stdio.h>
#include <stdlib.h>

#include "audio.h"

Audio *carregarAudio(const char *nomeArquivo)
{
    Audio *audio = malloc(sizeof(Audio));

    if(audio == NULL)
        return NULL;

    audio->info.format = 0;

    SNDFILE *arquivo =
        sf_open(nomeArquivo,
                SFM_READ,
                &audio->info);

    if(arquivo == NULL)
    {
        printf("%s\n", sf_strerror(NULL));

        free(audio);

        return NULL;
    }

    audio->amostras =
        malloc(audio->info.frames *
               audio->info.channels *
               sizeof(short));

    if(audio->amostras == NULL)
    {
        sf_close(arquivo);

        free(audio);

        return NULL;
    }

    sf_count_t total =
    audio->info.frames * audio->info.channels;

    sf_count_t lidas =
    sf_read_short(arquivo,
                  audio->amostras,
                  total);

printf("Esperado ler: %lld\n", (long long)total);
printf("Lidas: %lld\n", (long long)lidas);


printf("Primeiras amostras:\n");

for (int i = 0; i < 10; i++)
{
    printf("%d ", audio->amostras[i]);
}

printf("\n");

    sf_close(arquivo);

    return audio;
}

int salvarAudio(const char *nomeArquivo, Audio *audio)
{
    SF_INFO infoSaida;

    infoSaida.frames = audio->info.frames;
    infoSaida.samplerate = audio->info.samplerate;
    infoSaida.channels = audio->info.channels;
    infoSaida.format = SF_FORMAT_WAV | SF_FORMAT_PCM_16;
    infoSaida.sections = 0;
    infoSaida.seekable = 0;

    SNDFILE *saida = sf_open(nomeArquivo,
                             SFM_WRITE,
                             &infoSaida);

    if (saida == NULL)
    {
        printf("Erro ao abrir arquivo para escrita: %s\n",
               sf_strerror(NULL));
        return 0;
    }

    sf_count_t total =
        audio->info.frames * audio->info.channels;

    sf_count_t escritos =
        sf_write_short(saida,
                       audio->amostras,
                       total);

    printf("Esperado escrever: %lld\n",
           (long long)total);

    printf("Escritos: %lld\n",
           (long long)escritos);

    sf_close(saida);

    return escritos == total;
}

void imprimirInformacoes(Audio *audio)
{
    printf("\n");

    printf("===== AUDIO =====\n");

    printf("Frames: %lld\n",
           (long long)audio->info.frames);

    printf("Canais: %d\n",
           audio->info.channels);

    printf("Sample Rate: %d Hz\n",
           audio->info.samplerate);

    printf("Formato: 0x%X\n",
           audio->info.format);

    printf("Total de amostras: %lld\n",
           (long long)(audio->info.frames *
           audio->info.channels));

    printf("\n");
}

void destruirAudio(Audio *audio)
{
    free(audio->amostras);
    free(audio);
}