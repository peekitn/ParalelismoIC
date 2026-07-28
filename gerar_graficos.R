library(ggplot2)
library(gridExtra)

# 1. COLE AQUI OS DADOS DO SEU TERMINAL (Última execução)
threads <- c(1, 2, 4, 8, 16)
tempos <- c(0.624592, 0.369087, 0.230582, 0.150992, 0.128747) # Tempo em segundos
speedup <- c(1.00, 1.69, 2.71, 4.14, 4.85)
eficiencia <- c(100.0, 84.61, 67.72, 51.71, 30.32)

dados <- data.frame(threads, tempos, speedup, eficiencia)

# 2. Definição do tema acadêmico
tema_tcc <- theme_minimal(base_size = 14) +
  theme(plot.title = element_text(hjust = 0.5, face = "bold"),
        panel.grid.minor = element_blank())

# 3. Geração dos Gráficos
p1 <- ggplot(dados, aes(x = factor(threads), y = tempos, group = 1)) +
  geom_line(color = "steelblue", linewidth = 1) +
  geom_point(size = 3) +
  labs(title = "Tempo de Execução", x = "Threads", y = "Tempo (s)") +
  tema_tcc

p2 <- ggplot(dados, aes(x = factor(threads), y = speedup, group = 1)) +
  geom_line(color = "darkorange", linewidth = 1) +
  geom_point(size = 3) +
  labs(title = "Speedup", x = "Threads", y = "Speedup (x)") +
  tema_tcc

p3 <- ggplot(dados, aes(x = factor(threads), y = eficiencia, group = 1)) +
  geom_line(color = "forestgreen", linewidth = 1) +
  geom_point(size = 3) +
  labs(title = "Eficiência", x = "Threads", y = "Eficiência (%)") +
  tema_tcc

# 4. Salvar em PDF (Alta qualidade para TCC)
pdf("graficos_desempenho.pdf", width = 10, height = 4)
grid.arrange(p1, p2, p3, ncol = 3)
dev.off()

print("Gráficos gerados com sucesso: graficos_desempenho.pdf")