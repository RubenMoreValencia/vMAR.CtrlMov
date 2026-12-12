# Estado de aceptación · vMAR.CtrlMov 0.1.0 candidata

Fecha del registro: 12 de diciembre de 2026. Los resultados marcados como reportados proceden de las salidas de Terminal y RStudio compartidas por el investigador; no se ejecutaron en este entorno.

## Resultado del hito local

**Puertas nativas y oráculo matemático reportados como PASS**, dentro del alcance implementado en esta candidata. Esto no declara publicación, commit, etiqueta ni aceptación de capacidades aún no implementadas.

| Control | Estado reportado | Evidencia compartida |
|---|---|---|
| Proveedor NumAlg candidato | PASS | HEAD `3f358526315363b17569ae3a00ba37a810f92695`, rama `main`, árbol limpio; configuración, compilación e instalación completadas. |
| CtrlMov Release | PASS | Configuración y compilación; `ctest` 1/1 después de corregir el tamaño del bloque diagnóstico CARE/DARE. |
| ASan/UBSan | PASS | Configuración, compilación y `ctest` 1/1. |
| Instalación y consumidor C externo | PASS | Consumidor compilado y ejecutado: `K=[1, 1.73205080757]`, margen `0.866025403784`. |
| Símbolos y carga dinámica | PASS | Siete símbolos públicos observados con `nm`; `otool` mostró `LC_RPATH` al prefijo aislado de NumAlg y la dependencia `@rpath/libvmar_numalg.dylib`. |
| Oráculo CARE/DARE en R base | PASS | CARE `K=[1, 1.73205080757]`; DARE `K=[0.917074563114, 1.63559618505]`, margen `0.0829254368859`, convergencia en 202 iteraciones. |
| Binding Python | No implementado | No corresponde a esta distribución C23. |
| Binding/paquete R | No implementado | R se usó únicamente para calcular referencias independientes; el script no carga ni invoca la biblioteca C. |
| Integridad de la carpeta extraída | Pendiente de repetir | La verificación reportada de 20 archivos corresponde a la revisión previa; se añadieron ahora los README bilingües y el diagrama de arquitectura. Verificar el manifiesto actualizado de esta distribución. |
| Publicación, commit y tag | Pendiente por decisión del investigador | No realizados en esta aceptación. |

## Condición del expediente

La aceptación local de las funciones implementadas queda respaldada por los resultados reportados. El investigador informó que la revisión anterior pasó `shasum -a 256 -c SHA256SUMS` con 20 archivos en `OK`. Esta distribución agrega `README.en.md` y `docs/ARQUITECTURA_ECOSISTEMA.md`, por lo que su manifiesto debe verificarse de nuevo tras extraerla. El ZIP no contiene metadatos `.git` intencionalmente: esta es la carpeta fuente para que el investigador cree el repositorio desde GitHub Desktop. La versión 0.1.0 sigue identificada como **candidata no publicada**.
