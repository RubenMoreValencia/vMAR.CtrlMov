# vMAR.CtrlMov — Control físico y seguimiento de referencias

**Candidata 0.1.0 · MP-F6 · API nativa C23 · Filosofía DSNeuralRNAS**  
Rubén Alexander More Valencia · Universidad Nacional de Piura, Perú · MIT

[English README](README.en.md) · [Especificación MP-F6](docs/SPEC_MP_F6.md) · [API/ABI](docs/API_ABI.md) · [Estado de aceptación](docs/ESTADO_ACEPTACION.md) · [Aceptación macOS](docs/ACEPTACION_MACOS.md) · [Licencia MIT](LICENSE)

## Estado

Esta carpeta contiene la candidata inicial 0.1.0 y no incluye metadatos Git. La aceptación local de las funciones implementadas fue reportada en macOS para Release/CTest, ASan/UBSan, instalación, consumidor C externo, símbolos y resolución de NumAlg; el oráculo independiente en R calculó los valores CARE/DARE de referencia. El oráculo no invoca la biblioteca C y no constituye un binding R. Python y R no son interfaces de ejecución de esta distribución.

La revisión NumAlg usada para LQR es la candidata 1.3.0, commit `3f358526315363b17569ae3a00ba37a810f92695`, con NA-H01–04. El pin está en [dependencies.lock](docs/dependencies.lock). No se afirma que NumAlg 1.3.0 esté publicada ni aceptada. La versión CtrlMov 0.1.0 también permanece como candidata no publicada. Consulte el [expediente](docs/ESTADO_ACEPTACION.md). Después de incorporar esta carpeta a su repositorio local, ejecute `shasum -a 256 -c SHA256SUMS`.

## Responsabilidades en el ecosistema vMAR

```mermaid
flowchart LR
    N["vMAR.NumAlg<br/>álgebra y CARE/DARE"] -->|"NA-H04 fijado por commit"| C["vMAR.CtrlMov<br/>tarea, referencia y ley de control"]
    E["vMAR.EQUDIF<br/>contratos de estado y entradas"] -.->|"contrato; no dependencia de compilación"| C
    C -->|"campo de control; no integra"| V["vMAR<br/>integrador existente"]
    G["GeoAlgSpa y CinEstArt<br/>geometría y cinemática"] -.->|"adaptador cuando la tarea lo requiere"| C
    D["DinDifMBody<br/>dinámica y entradas por etapa aceptadas"] -.->|"adaptador opcional"| C
```

Las líneas punteadas representan contratos o adaptadores opcionales, no dependencias obligatorias del núcleo. Las referencias de los proyectos están en [Arquitectura del ecosistema](docs/ARQUITECTURA_ECOSISTEMA.md).

| Proyecto | Papel relacionado con CtrlMov | Referencia |
|---|---|---|
| [vMAR.NumAlg](https://github.com/RubenMoreValencia/vMAR.NumAlg) | Operaciones algebraicas; el candidato fijado aporta CARE/DARE mediante NA-H04. | [Pin de esta candidata](docs/dependencies.lock) |
| [vMAR](https://github.com/RubenMoreValencia/vMAR) | Integra campos diferenciales. CtrlMov entrega el campo de control y no desarrolla otro integrador. | Repositorio del núcleo vMAR |
| [vMAR.EQUDIF](https://github.com/RubenMoreValencia/vMAR.EQUDIF) | Formaliza sistemas de estado y entradas; CtrlMov consume estos contratos cuando corresponde. | Repositorio EQUDIF |
| [vMAR.GeoAlgSpa](https://github.com/RubenMoreValencia/vMAR.GeoAlgSpa) y [vMAR.CinEstArt](https://github.com/RubenMoreValencia/vMAR.CinEstArt) | Geometría de tarea y cinemática articulada cuando un adaptador concreto lo requiere. | Repositorios especializados |
| [vMAR.DinDifMBody](https://github.com/RubenMoreValencia/vMAR.DinDifMBody) | Dinámica directa/inversa y entradas por etapa que estén aceptadas; consumo mediante adaptador. | Repositorio de dinámica multicuerpo |

La tabla enlaza proyectos; no declara que todos sean dependencias de compilación ni certifica una versión de proveedor distinta de la que consta en el lock.

## Alcance inicial

- Mapeo de error con dimensiones independientes para referencia, salida y tarea.
- Ley PID continua y muestreada, saturación y anti-windup opcional.
- Diseño LQR CARE/DARE sobre modelos lineales aportados por el consumidor, usando NumAlg.
- Aplicación de realimentación y métricas de error, esfuerzo, saturación y margen informado.

Las matrices son `double` en orden por filas. PID continuo entrega un campo para componer con la dinámica del sistema; CtrlMov no integra. DARE recibe matrices ya discretizadas. Los diagnósticos LQR corresponden al modelo y supuestos suministrados: no garantizan estabilidad global, robustez ni estabilidad bajo saturación.

No incluye planificación, optimización general, discretización universal, solución DAE, contacto, motor multicuerpo ni política aprendida. MLP, MLP.RL, Image, Prototypes y ADTR no son dependencias obligatorias.

## Construcción C23

Use un compilador C23, CMake 3.21 o posterior y una instalación de NumAlg correspondiente al commit fijado. Desde la raíz del proyecto:

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH="/ruta/al/prefijo/NumAlg" -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
cmake --install build --prefix "$PWD/stage"
```

Para aceptación local, consumidor instalado y oráculo matemático, siga [ACEPTACION_MACOS.md](docs/ACEPTACION_MACOS.md). Las pruebas y resultados se deben reportar solo para la máquina donde se ejecutaron.
