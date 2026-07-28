#include <stdio.h>
#include <stdlib.h>
#include "logger.h"

void append_profiling_data(const char* filename, const char* arquivo, int frames, int threads, double tempo_kernel, double tempo_pci) {
    FILE *fp = fopen(filename, "a");
    if (fp == NULL) {
        perror("Erro ao abrir arquivo de log");
        return;
    }
    
    // Escreve os dados no formato CSV
    fprintf(fp, "%s,%d,%d,%f,%f\n", arquivo, frames, threads, tempo_kernel, tempo_pci);
    
    fclose(fp);
}
