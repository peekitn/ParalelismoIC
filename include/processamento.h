#ifndef PROCESSAMENTO_H
#define PROCESSAMENTO_H

#include "audio.h"

/* Ajusta o volume multiplicando cada amostra por um ganho */
void aumentarVolume(Audio *audio, float ganho);

/* Retorna a maior amplitude encontrada */
short encontrarPico(Audio *audio);

/* Reduz o volume */
void diminuirVolume(Audio *audio, float ganho);

/* Inverte a ordem das amostras (efeito de áudio ao contrário) */
void inverterAudio(Audio *audio);

/* Inverte a fase do sinal */
void inverterFase(Audio *audio);

/* Normaliza o áudio para evitar clipping */
void normalizar(Audio *audio);

#endif