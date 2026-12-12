# API y ABI · vMAR.CtrlMov 0.1.0 candidata

La interfaz C23 expone funciones planas y matrices row-major. Esta apertura establece ABI epoch `0` como candidata experimental: no es una promesa de compatibilidad estable. Cambios incompatibles anteriores al cierre pueden ajustar el contrato; una vez aceptada la distribución, los cambios se gobiernan por versionado explícito.

## Funciones

| Función | Contrato |
|---|---|
| `vmar_ctrlmov_error_map` | `e = Cr r - Cy y`; permite `nr != ny` y `ne` independiente. |
| `vmar_ctrlmov_pid_sampled_step` | Un paso discreto puro respecto del tiempo de planta; estado de longitud `3ne`. |
| `vmar_ctrlmov_pid_continuous_field` | Evalúa `u` y `ż` en un punto de etapa; estado de longitud `2ne`. No integra. |
| `vmar_ctrlmov_lqr_design` | Llama `vmar_nah_run(CARE/DARE)`; entrega `X`, `K` y diagnósticos de NumAlg. |
| `vmar_ctrlmov_lqr_apply` | Aplica `u_ref-K(x-x_ref)` y limita la acción si se entregan cotas. |
| `vmar_ctrlmov_metrics_update` | Acumula diagnósticos ponderados por el intervalo recibido. Inicialice la estructura en cero. |

## Matriz y estado

Todos los tamaños están en elementos `double`; la multiplicación de dimensiones se valida antes de reservar memoria. Los punteros de entrada requeridos deben ser válidos y no solaparse con salidas/estado mutables. Los límites se entregan ambos o ninguno y deben satisfacer `lower[i] <= upper[i]`. `Kaw` es opcional; en PID continuo la corrección anti-windup solo se calcula cuando también se entrega la acción realmente aplicada.

`vmar_ctrlmov_pid_sampled_step` usa el factor exacto `1-exp(-dt/Tf)` para el filtro derivativo y trapezoide para el integrador; el primer paso usa el error previo almacenado, que debe inicializarse a cero o al error inicial conocido. Las cotas de saturación se aplican después de calcular la ley sin saturar. El back-calculation corrige el estado integral para el paso siguiente. `derivative_filter_time` debe ser positivo; el API no introduce tolerancias ocultas para saturación. `saturation_tolerance` de las métricas está expresada en las unidades de cada entrada.

Las métricas `error_squared_integral` y `effort_squared_integral` son sumas rectangulares por muestra de `dt * ||e||₂²` y `dt * ||u_applied||₂²`; sus unidades son respectivamente unidades de error al cuadrado por segundo y unidades de esfuerzo al cuadrado por segundo. `max_*_norm` usa norma euclidiana. Los límites numéricos del diseño LQR los informa y valida NumAlg; CtrlMov propaga el margen y residuo devueltos sin reinterpretarlos como garantías universales.

## Estado ante errores

Las funciones que mutan estado u outputs calculan primero en almacenamiento temporal. Si una entrada es inválida, no finita, el tamaño desborda o falla una asignación/operación numérica, no escriben parcialmente en los buffers de salida ni en el estado del PID muestreado. Los códigos específicos están en `vmar_ctrlmov_status`.

## Dependencia algebraica

La función LQR usa la interfaz independiente NA-H de NumAlg 1.3.0 candidata. CARE/DARE y sus diagnósticos pertenecen a NumAlg. CtrlMov no llama inversas explícitas, no discretiza el modelo continuo y no vuelve a resolver Riccati.
