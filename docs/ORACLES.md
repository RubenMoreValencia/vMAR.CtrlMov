# Referencias independientes y alcance de los contrastes

Los casos iniciales se contrastan con resultados analíticos documentados para NumAlg NA-H:

- Doble integrador continuo, `A=[[0,1],[0,0]]`, `B=[[0],[1]]`, `Q=I`, `R=[1]`: `K=[1,sqrt(3)]`, margen continuo `sqrt(3)/2`.
- Doble integrador muestreado con `Ad=[[1,0.1],[0,1]]`, `Bd=[[0.005],[0.1]]`, `Q=I`, `R=[1]`: `K≈[0.91707456,1.63559619]` y margen discreto aproximado `0.08292544`.

El cálculo independiente CARE/DARE con R base está en `reference/run_in_RStudio_CTRL_MOV_0_1_0.R`. Su salida compartida el 12 de diciembre de 2026 fue `PASS`, con DARE convergente en 202 iteraciones. El script calcula referencias; no carga ni invoca la biblioteca C. Por tanto, su salida es un oráculo numérico para cotejar con las pruebas nativas, no una prueba de binding o de interoperabilidad R–C.

Los casos no lineales y PID tendrán referencias analíticas de trayectoria y malla refinada en sus hitos correspondientes. Esta apertura no declara esas pruebas ni la estabilidad global de una planta no lineal.
