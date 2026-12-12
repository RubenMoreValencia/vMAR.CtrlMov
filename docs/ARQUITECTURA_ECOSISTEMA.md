# Responsabilidades de CtrlMov en el ecosistema vMAR

Este mapa resume las fronteras del MP-F6 de acuerdo con el Plan Maestro y la Directiva de escalabilidad funcional. Las referencias apuntan a los proyectos fuente; los contratos de dependencia vigentes de CtrlMov están en `dependencies.lock`.

```mermaid
flowchart TB
    subgraph Inputs["Entradas seleccionadas por el consumidor"]
      M["Modelo/estado del sistema"]
      R["Tarea y referencia"]
    end
    N["vMAR.NumAlg<br/>álgebra; CARE/DARE NA-H04"]
    E["vMAR.EQUDIF<br/>contrato de estado y entradas"]
    G["GeoAlgSpa / CinEstArt<br/>adaptadores geométricos o cinemáticos"]
    D["DinDifMBody<br/>adaptador de dinámica aceptada"]
    C["vMAR.CtrlMov<br/>selecciona tarea, referencia y ley"]
    V["vMAR<br/>integra el campo diferencial"]
    M --> C
    R --> C
    N -->|"dependencia fijada para CARE/DARE"| C
    E -. "contrato, no dependencia obligatoria" .-> C
    G -. "solo cuando la tarea lo requiere" .-> C
    D -. "solo ante capacidad/entrada aceptada" .-> C
    C -->|"PID continuo: campo y estado del controlador"| V
```

## Tabla de límites funcionales

| Proyecto | Responsabilidad que CtrlMov consume | Límite de CtrlMov |
|---|---|---|
| [vMAR.NumAlg](https://github.com/RubenMoreValencia/vMAR.NumAlg) | Operaciones algebraicas y, para esta candidata, CARE/DARE NA-H04 desde el commit fijado. | No duplica factorizaciones ni resuelve Riccati. |
| [vMAR](https://github.com/RubenMoreValencia/vMAR) | Integración de campos diferenciales. | No implementa un segundo integrador. |
| [vMAR.EQUDIF](https://github.com/RubenMoreValencia/vMAR.EQUDIF) | Contratos matemáticos de sistemas de estado y entradas. | No reimplementa el modelo de estado. No es dependencia de compilación obligatoria. |
| [vMAR.GeoAlgSpa](https://github.com/RubenMoreValencia/vMAR.GeoAlgSpa) | Operadores geométricos para tareas espaciales mediante adaptadores específicos. | No incorpora álgebra geométrica al núcleo de control. |
| [vMAR.CinEstArt](https://github.com/RubenMoreValencia/vMAR.CinEstArt) | Cinemática articulada cuando una tarea lo requiere. | No es planificador ni solucionador de cinemática inversa. |
| [vMAR.DinDifMBody](https://github.com/RubenMoreValencia/vMAR.DinDifMBody) | Dinámica directa/inversa y entradas por etapa que cuenten con aceptación aplicable. | No es motor de dinámica, solucionador DAE ni sistema de contacto. |

Los adaptadores especializados se añaden por un consumidor concreto y documentado. MLP, MLP.RL, Image, Prototypes y ADTR no forman parte de las dependencias obligatorias de CtrlMov.

## Referencias

- [vMAR.NumAlg](https://github.com/RubenMoreValencia/vMAR.NumAlg)
- [vMAR](https://github.com/RubenMoreValencia/vMAR)
- [vMAR.EQUDIF](https://github.com/RubenMoreValencia/vMAR.EQUDIF)
- [vMAR.GeoAlgSpa](https://github.com/RubenMoreValencia/vMAR.GeoAlgSpa)
- [vMAR.CinEstArt](https://github.com/RubenMoreValencia/vMAR.CinEstArt)
- [vMAR.DinDifMBody](https://github.com/RubenMoreValencia/vMAR.DinDifMBody)

Estos enlaces identifican proyectos del ecosistema. No representan por sí solos una versión aceptada ni modifican los pins de otros repositorios.
