#ifndef BENCHMARK_OPENMP_H
#define BENCHMARK_OPENMP_H


void executarBenchmarkOpenMP(
    char *arquivo,
    int threads
);


double medirTempoOpenMP(
    char *arquivo,
    int threads
);


#endif