#!/bin/bash

# Lista de configurações para testar
CONFIGS=(64 128 256 512)

echo "Iniciando testes de performance..."

for THREADS in "${CONFIGS[@]}"; do
    echo "Testando com $THREADS threads..."
    
    # Se você quiser que o código leia o valor do argumento,
    # certifique-se de que o main.c está configurado para passar isso para o reduzRuidoCUDA.
    ./main $THREADS
done

echo "Testes concluídos! Verifique resultados/benchmark.csv"