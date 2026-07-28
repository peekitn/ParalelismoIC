import pandas as pd
import matplotlib.pyplot as plt
import os

# --- CONFIGURAÇÃO ---
caminho = 'resultados/benchmark.csv'
# Coloque aqui o tempo que o seu código levou na versão SEQUENCIAL (em segundos)
TEMPO_SEQUENCIAL = 0.05 

if not os.path.exists(caminho):
    print(f"ERRO: O arquivo '{caminho}' não foi encontrado.")
else:
    # Lê o CSV
    df = pd.read_csv(caminho, names=['Arquivo', 'Frames', 'Threads', 'Tempo_Kernel', 'Tempo_PCI'])
    
    # 1. Agrupa pela média para ter dados limpos
    df_grouped = df.groupby('Threads')[['Tempo_Kernel', 'Tempo_PCI']].mean().reset_index()
    
    # 2. Calcula as métricas de TCC
    df_grouped['Speedup'] = TEMPO_SEQUENCIAL / df_grouped['Tempo_Kernel']
    df_grouped['Eficiencia'] = (df_grouped['Speedup'] / df_grouped['Threads']) * 100
    
    print("Dados processados com sucesso!")
    print(df_grouped)

    try:
        # --- GRÁFICO 1: Tempo (O que você já tinha) ---
        fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(15, 6))
        
        df_grouped.plot(x='Threads', y=['Tempo_Kernel', 'Tempo_PCI'], kind='bar', ax=ax1)
        ax1.set_title('Performance Média (Tempo)')
        ax1.set_ylabel('Tempo (s)')
        
        # --- GRÁFICO 2: Speedup e Eficiência (As novas métricas) ---
        df_grouped.plot(x='Threads', y=['Speedup'], kind='line', marker='o', ax=ax2, color='green')
        ax2.set_title('Speedup Paralelo')
        ax2.set_ylabel('Speedup (x)')
        
        plt.tight_layout()
        plt.show()
        print("Gráficos gerados com sucesso!")
        
    except Exception as e:
        print(f"Erro ao gerar gráfico: {e}")