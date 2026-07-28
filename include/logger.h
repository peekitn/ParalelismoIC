#ifndef LOGGER_H
#define LOGGER_H

#ifdef __cplusplus
extern "C" {
#endif

void append_profiling_data(const char* filename, const char* arquivo, int frames, int threads, double tempo_kernel, double tempo_pci);

#ifdef __cplusplus
}
#endif

#endif
