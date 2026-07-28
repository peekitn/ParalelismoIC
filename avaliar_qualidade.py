import sys
import numpy as np
import librosa
from pystoi import stoi
from pesq import pesq

def calcular_snr(ref, proc):
    # Calcula a Relação Sinal-Ruído em decibéis (dB)
    ruido = ref - proc
    potencia_ref = np.sum(ref ** 2)
    potencia_ruido = np.sum(ruido ** 2)
    
    # Evita divisão por zero
    if potencia_ruido == 0:
        return float('inf')
        
    return 10 * np.log10(potencia_ref / potencia_ruido)

if len(sys.argv) != 3:
    print("Uso correto: python3 avaliar_qualidade.py <audio_sujo.wav> <audio_limpo.wav>")
    sys.exit(1)

arq_sujo = sys.argv[1]
arq_limpo = sys.argv[2]

print("Carregando audios e equalizando taxas de amostragem para 16kHz (Requisito PESQ)...")

# Carrega os audios em mono e 16000 Hz 
ref, sr = librosa.load(arq_sujo, sr=16000, mono=True)
proc, _ = librosa.load(arq_limpo, sr=16000, mono=True)

# Garante que ambos tenham o exato mesmo tamanho (trunca o final se necessario)
min_len = min(len(ref), len(proc))
ref = ref[:min_len]
proc = proc[:min_len]

print("Calculando metricas...")

snr_val = calcular_snr(ref, proc)
stoi_val = stoi(ref, proc, 16000, extended=False)
pesq_val = pesq(16000, ref, proc, 'wb') # 'wb' = Wideband (banda larga)

print("\n===== RESULTADOS DA QUALIDADE DE AUDIO =====")
print(f"Arquivo analisado: {arq_limpo}")
print(f"SNR (Relacao Sinal-Ruido):   {snr_val:.2f} dB (Quanto maior/positivo, melhor)")
print(f"PESQ (Qualidade Percebida):  {pesq_val:.2f} (Escala ITU: -0.5 a 4.5)")
print(f"STOI (Inteligibilidade):     {stoi_val:.2f} (Escala: 0.0 a 1.0)")
print("============================================\n")