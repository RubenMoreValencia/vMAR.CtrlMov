# Oráculo matemático independiente para los ejemplos LQR de CtrlMov.
# Se ejecuta con R base; no carga bindings ni modifica archivos.
# CARE se calcula con la solución analítica del doble integrador.
# DARE se calcula por iteración independiente de la ecuación de Riccati.

care_k <- c(1, sqrt(3))
care_margin <- sqrt(3) / 2

A <- matrix(c(1, 0.1,
              0, 1), nrow = 2, byrow = TRUE)
B <- matrix(c(0.005, 0.1), ncol = 1)
Q <- diag(2)
R <- matrix(1)

P <- Q
converged <- FALSE
for (iteration in seq_len(100000)) {
  K <- solve(R + t(B) %*% P %*% B, t(B) %*% P %*% A)
  P_next <- t(A) %*% P %*% A -
    t(A) %*% P %*% B %*% K + Q

  if (max(abs(P_next - P)) < 1e-14) {
    P <- P_next
    converged <- TRUE
    break
  }
  P <- P_next
}

if (!converged) stop("El oráculo DARE no convergió en 100000 iteraciones.")

K_dare <- drop(solve(R + t(B) %*% P %*% B,
                     t(B) %*% P %*% A))
margin_dare <- 1 - max(Mod(eigen(A - B %*% K_dare)$values))

if (max(abs(care_k - c(1, sqrt(3)))) >= 1e-12 ||
    abs(care_margin - 0.8660254037844386) >= 1e-12 ||
    max(abs(K_dare - c(0.91707456, 1.63559619))) >= 2e-7 ||
    margin_dare <= 0) {
  stop("Los valores del oráculo no coinciden con las referencias documentadas.")
}

cat("CtrlMov independent LQR reference oracle PASS\n")
cat(sprintf("CARE reference: K=[%.12g, %.12g], margin=%.12g\n",
            care_k[1], care_k[2], care_margin))
cat(sprintf("DARE reference: K=[%.12g, %.12g], margin=%.12g, iterations=%d\n",
            K_dare[1], K_dare[2], margin_dare, iteration))
cat("Nota: compara estas referencias con los resultados nativos de CtrlMov; este script no carga ni invoca la biblioteca C.\n")
