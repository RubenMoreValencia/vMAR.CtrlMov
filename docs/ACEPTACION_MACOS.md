# Aceptación local macOS · vMAR.CtrlMov

Esta distribución es una biblioteca C23. La secuencia local se agrupa en puertas; se detiene ante el primer fallo. Los resultados reportados se registran en `ESTADO_ACEPTACION.md` y corresponden a la máquina del investigador.

## Puertas de aceptación

1. **Fuente y dependencia:** confirmar el commit exacto NumAlg del lock, compilar e instalar NumAlg en un prefijo aislado.
2. **Nativo:** configurar y compilar CtrlMov Release, ejecutar CTest, compilar y ejecutar con ASan/UBSan.
3. **Consumo instalado y ABI:** instalar CtrlMov; compilar y ejecutar el consumidor externo; verificar símbolos públicos y la ruta de carga de NumAlg.
4. **Referencia matemática:** en RStudio ejecutar el oráculo CARE/DARE con R base:

```r
setwd("/Users/rubenmorevalencia/Desktop/vMAR_Proyecto/vMAR.CtrlMov")
source("reference/run_in_RStudio_CTRL_MOV_0_1_0.R", encoding = "UTF-8")
```

El oráculo calcula referencias y no carga la biblioteca C. Cotejar su salida con los resultados nativos. No hay bindings Python ni paquete R en esta distribución.
5. **Cierre:** verificar el manifiesto SHA-256 y actualizar el estado documental solo con resultados efectivamente compartidos o recibos conservados.

## Estado observado

Las salidas de aceptación macOS compartidas el 12 de diciembre de 2026, incluida la verificación de 20 hashes, están resumidas en `ESTADO_ACEPTACION.md`. El ZIP no incluye `.git`; la incorporación a un repositorio local y su revisión en GitHub Desktop preceden a la decisión de publicar. No se han creado commit, etiqueta ni publicación remota.
