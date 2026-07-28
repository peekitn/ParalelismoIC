#ifndef BENCHMARK_H
#define BENCHMARK_H

#include "audio.h"

void executarBenchmark(char *arquivo);

double medirTempoSequencial(Audio *audio);

#endif