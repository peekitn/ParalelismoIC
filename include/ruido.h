#ifndef RUIDO_H
#define RUIDO_H

#include "audio.h"

#define TAMANHO_JANELA 4096


void estimarRuido(Audio *audio);

void reduzirRuidoPorJanelas(Audio *audio);

void reduzirRuidoOverlap(Audio *audio);


#endif