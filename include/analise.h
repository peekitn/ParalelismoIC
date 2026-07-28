#ifndef ANALISE_H
#define ANALISE_H

#include "audio.h"

void mostrarAmostras(Audio *audio, int quantidade);

float calcularDuracao(Audio *audio);

int exportarCSV(Audio *audio, const char *arquivo);

#endif