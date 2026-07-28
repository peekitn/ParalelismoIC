/* ETAPA 1 */

#ifndef AUDIO_H
#define AUDIO_H

#include <sndfile.h>

typedef struct
{
    SF_INFO info;

    short *amostras;

} Audio;

/* Carrega um WAV */
Audio *carregarAudio(const char *nomeArquivo);

/* Salva um WAV */
int salvarAudio(const char *nomeArquivo,
                Audio *audio);

/* Libera memória */
void destruirAudio(Audio *audio);

/* Mostra informações */
void imprimirInformacoes(Audio *audio);

#endif