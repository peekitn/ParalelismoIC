# Processador de Fala de Alto Desempenho para Implantes Cocleares (HPC-CI)

Este projeto implementa uma plataforma de prototipagem e simulação de alto nível para processamento digital de sinais (DSP) voltada para implantes cocleares. O foco principal é a viabilização de algoritmos complexos — como decomposição em sub-bandas, filtragem espectral e redução de ruído — utilizando técnicas de Computação de Alto Desempenho (HPC).

---

## Objetivo do Projeto

O objetivo é fornecer um ambiente de testes capaz de validar *pipelines* de processamento de áudio, explorando o potencial de arquiteturas paralelas para otimizar o tempo de execução (latência) e suportar processamento em tempo real.

O sistema compara a eficiência de três paradigmas computacionais:

1. **Sequencial (Baseline):** Execução serial para estabelecimento de uma métrica de referência.
2. **OpenMP:** Paralelismo em memória compartilhada (CPU multicore).
3. **CUDA:** Paralelismo massivo utilizando GPU NVIDIA.

---

## Arquitetura do Sistema

O sistema simula o fluxo de processamento de um processador de fala para implantes cocleares:

- **Aquisição:** leitura de arquivos `.wav` utilizando `libsndfile`.
- **Processamento espectral:** FFT (Fast Fourier Transform) com `fftw3`.
- **Decomposição:** banco de filtros para separação em bandas de frequência.
- **Redução de ruído:** aplicação de algoritmos de supressão de ruído.
- **Reconstrução:** IFFT (Inverse Fast Fourier Transform).

---

## Pré-requisitos

Para compilar e executar o projeto é necessário possuir:

- GCC com suporte ao OpenMP
- NVIDIA CUDA Toolkit (`nvcc`)
- `libsndfile`
- `fftw3`
- `cuFFT` (incluído no CUDA Toolkit)

---

## Compilação

```bash
make clean
make
```

## Execução

```bash
./main
```

---

## Análise de Desempenho

O projeto enfatiza a avaliação de desempenho, uma vez que processadores de fala para implantes cocleares exigem baixa latência.

### OpenMP

- Alto desempenho em CPUs multicore.
- Speedup obtido por meio da distribuição das janelas de áudio entre múltiplos núcleos.

### CUDA

- Excelente desempenho para grandes volumes de dados.
- Para arquivos curtos, o overhead da transferência Host ↔ Device (PCIe) reduz os ganhos.
- Mais indicado para processamento em lote (*batch*) ou fluxos contínuos de áudio.

---

## Tecnologias Utilizadas

- Linguagem C
- OpenMP
- CUDA
- FFTW3
- cuFFT
- libsndfile
- Makefile






francisco@alexandre:~/implante-coclear$ python avaliar_qualidade.py audio/freesound_community-interference-radio-tv-data-computer-hard-drive-7122.wav audio/saida_sem_ruido.wav