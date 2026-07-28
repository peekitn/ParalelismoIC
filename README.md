# Processador de Fala de Alto Desempenho para Implantes Cocleares (HPC-CI)

Este projeto implementa uma plataforma de prototipagem e simulação de alto nível para processamento digital de sinais (DSP) voltada para implantes cocleares. O foco principal é a viabilização de algoritmos complexos — como decomposição em sub-bandas, filtragem espectral e redução de ruído — utilizando técnicas de Computação de Alto Desempenho (HPC).

## Objetivo do Projeto
O objetivo é fornecer um ambiente de testes capaz de validar *pipelines* de processamento de áudio, explorando o potencial de arquiteturas paralelas para otimizar o tempo de execução (latência) e suportar processamento em tempo real. O sistema compara a eficiência de três paradigmas computacionais:
1.  **Sequencial (Baseline):** Execução serial para estabelecimento de métrica base.
2.  **OpenMP:** Paralelismo de memória compartilhada (CPU Multicore).
3.  **CUDA:** Paralelismo massivo em GPU (NVIDIA).

## Arquitetura do Sistema
O sistema simula o fluxo bi-inspirado de um processador de fala clínico:
*   **Aquisição:** Leitura de arquivos `.wav` via `libsndfile`.
*   **Processamento Espectral:** FFT (Fast Fourier Transform) via `fftw3`.
*   **Decomposição:** Banco de Filtros para análise de bandas de frequência[cite: 1].
*   **Limpeza:** Algoritmos de redução de ruído.
*   **Reconstrução:** IFFT (Inverse Fast Fourier Transform).

## Pré-requisitos
Para compilar e executar o projeto, você precisará de:
- `nvcc` (NVIDIA CUDA Compiler)
- `libsndfile`
- `fftw3`
- `cufft` (integrado ao CUDA Toolkit)

## Como Compilar e Executar
O projeto utiliza um `Makefile` para gerenciar a compilação paralela e dependências:

1. **Limpar arquivos compilados:**
   ```bash
   make clean








francisco@alexandre:~/implante-coclear$ python avaliar_qualidade.py audio/freesound_community-interference-radio-tv-data-computer-hard-drive-7122.wav audio/saida_sem_ruido.wav