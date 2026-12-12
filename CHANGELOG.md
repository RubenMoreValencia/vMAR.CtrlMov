# Historial de cambios

## 0.1.0 · candidata de apertura MP-F6

- Proyecto nuevo para control físico, separado de meta-control neuronal.
- API C23 para mapeo MIMO de error, PID continuo y muestreado, saturación y métricas.
- Adaptador LQR CARE/DARE hacia vMAR.NumAlg NA-H04, fijado al commit candidato `3f358526315363b17569ae3a00ba37a810f92695`.
- Estructura instalable CMake y consumidor C externo inicial.
- Aceptación local reportada en macOS: Release/CTest, ASan/UBSan, instalación, consumidor C externo, símbolos/RPATH y oráculo matemático independiente CARE/DARE en R; véase `docs/ESTADO_ACEPTACION.md`.
- No incluye bindings Python ni paquete R; el script R calcula referencias y no invoca la biblioteca C.
- README bilingüe y diagrama Mermaid de responsabilidades del ecosistema vMAR.
- No se creó commit, etiqueta ni release; permanece como candidata no publicada.
