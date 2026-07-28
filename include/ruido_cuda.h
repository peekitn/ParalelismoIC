#ifndef RUIDO_CUDA_H
#define RUIDO_CUDA_H

#include "audio.h"

#ifdef __cplusplus
extern "C" {
#endif

void reduzirRuidoCUDA(Audio *audio, int threadsPorBloco);

#ifdef __cplusplus
}
#endif

#endif