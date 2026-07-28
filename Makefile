CC=nvcc

CFLAGS=-Iinclude -Xcompiler "-fopenmp -Wall -Wextra" -arch=sm_60

LIBS=-lsndfile -lfftw3 -lcufft -lm

SRC=src/main.c src/audio.c src/processamento.c src/analise.c src/fft.c src/filtro.c src/ifft.c src/ruido.c src/benchmark.c src/ruido_openmp.c src/benchmark_openmp.c src/ruido_cuda.cu src/benchmark_cuda.c src/logger.c

all:
	$(CC) $(SRC) $(CFLAGS) $(LIBS) -o main

clean:
	rm -f main
