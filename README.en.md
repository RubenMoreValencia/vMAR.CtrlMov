# vMAR.CtrlMov — Physical control and reference tracking

**Candidate 0.1.0 · MP-F6 · Native C23 API · DSNeuralRNAS philosophy**  
Rubén Alexander More Valencia · National University of Piura, Peru · MIT

[Español](README.md) · [MP-F6 specification](docs/SPEC_MP_F6.md) · [API/ABI](docs/API_ABI.md) · [Acceptance status](docs/ESTADO_ACEPTACION.md) · [macOS acceptance](docs/ACEPTACION_MACOS.md) · [MIT license](LICENSE)

## Status

This folder contains the initial 0.1.0 candidate and has no Git metadata. Local acceptance of the implemented functions was reported on macOS for Release/CTest, ASan/UBSan, installation, an external C consumer, public symbols, and NumAlg runtime resolution. The independent R oracle computed CARE/DARE reference values. It does not invoke the C library and is not an R binding. Python and R are not runtime interfaces in this distribution.

The NumAlg revision used for LQR is candidate 1.3.0, commit `3f358526315363b17569ae3a00ba37a810f92695`, providing NA-H01–04. The pin is recorded in [dependencies.lock](docs/dependencies.lock). This does not claim that NumAlg 1.3.0 is published or accepted. CtrlMov 0.1.0 also remains an unpublished candidate. See the [acceptance record](docs/ESTADO_ACEPTACION.md). After adding this source folder to its local Git repository, run `shasum -a 256 -c SHA256SUMS`.

## Responsibilities in the vMAR ecosystem

```mermaid
flowchart LR
    N["vMAR.NumAlg<br/>algebra and CARE/DARE"] -->|"NA-H04 pinned by commit"| C["vMAR.CtrlMov<br/>task, reference and control law"]
    E["vMAR.EQUDIF<br/>state and input contracts"] -.->|"contract; no build dependency"| C
    C -->|"control field; does not integrate"| V["vMAR<br/>existing integrator"]
    G["GeoAlgSpa and CinEstArt<br/>geometry and kinematics"] -.->|"adapter when required by a task"| C
    D["DinDifMBody<br/>accepted dynamics and stage inputs"] -.->|"optional adapter"| C
```

Dashed edges represent contracts or optional adapters, not mandatory core build dependencies. Project references and role boundaries are documented in [Ecosystem architecture](docs/ARQUITECTURA_ECOSISTEMA.md).

| Project | Role related to CtrlMov | Reference |
|---|---|---|
| [vMAR.NumAlg](https://github.com/RubenMoreValencia/vMAR.NumAlg) | Algebraic operations; the pinned candidate provides CARE/DARE through NA-H04. | [This candidate's pin](docs/dependencies.lock) |
| [vMAR](https://github.com/RubenMoreValencia/vMAR) | Integrates differential fields. CtrlMov provides a control field and does not implement another integrator. | vMAR core repository |
| [vMAR.EQUDIF](https://github.com/RubenMoreValencia/vMAR.EQUDIF) | Formalizes state-system and input contracts, consumed when applicable. | EQUDIF repository |
| [vMAR.GeoAlgSpa](https://github.com/RubenMoreValencia/vMAR.GeoAlgSpa) and [vMAR.CinEstArt](https://github.com/RubenMoreValencia/vMAR.CinEstArt) | Task geometry and articulated kinematics when a concrete adapter requires them. | Specialized repositories |
| [vMAR.DinDifMBody](https://github.com/RubenMoreValencia/vMAR.DinDifMBody) | Accepted forward/inverse dynamics and stage inputs, consumed through an adapter. | Multibody dynamics repository |

The table links projects; it does not make every project a build dependency or certify any provider version beyond the lock.

## Initial scope

- Error mapping with independent reference, output, and task dimensions.
- Continuous and sampled PID, saturation, and optional anti-windup.
- LQR CARE/DARE design for linear models supplied by the consumer, using NumAlg.
- Feedback application and metrics for error, effort, saturation, and reported margin.

Matrices are row-major `double`. Continuous PID exposes a field for composition with system dynamics; CtrlMov does not integrate. DARE receives already-discretized matrices. LQR diagnostics apply to the supplied model and assumptions; they do not guarantee global stability, robustness, or stability under saturation.

Trajectory planning, general optimization, universal discretization, DAE solving, contact, a multibody engine, and learned policies are out of scope. MLP, MLP.RL, Image, Prototypes, and ADTR are not mandatory dependencies.

## C23 build

Use a C23 compiler, CMake 3.21 or newer, and a NumAlg installation matching the pinned commit. From the project root:

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH="/path/to/NumAlg/prefix" -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
cmake --install build --prefix "$PWD/stage"
```

For local acceptance, the installed consumer, and the mathematical oracle, see [ACEPTACION_MACOS.md](docs/ACEPTACION_MACOS.md). Report test results only for the machine where they were run.
