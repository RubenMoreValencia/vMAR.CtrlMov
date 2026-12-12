# SPEC-08 · vMAR.CtrlMov · candidato de implementación

## Propósito

Implementar control físico para regulación y seguimiento de referencias. CtrlMov decide la tarea, la referencia y la ley de control; no es meta-control neuronal. El alcance inicial cubre mapas de error MIMO, leyes PID continuas y muestreadas, diseño LQR continuo/discreto mediante CARE/DARE de vMAR.NumAlg NA-H04, aplicación de realimentación, saturación y métricas de seguimiento.

## Contrato de dimensiones

Las dimensiones de planta y controlador se declaran por separado: `nx` estado, `nu` entrada, `ny` salida, `nr` referencia, `ne` tarea/error y `nc` estado interno. Se permite `ny != nr`; el error se define por `e = Cr r - Cy y`, con `Cr` de `ne×nr` y `Cy` de `ne×ny`. Las ganancias PID son `nu×ne`. El estado discreto PID contiene `3ne` valores (integral, error previo y derivada filtrada); el estado del campo continuo contiene `2ne` valores (integral y derivada filtrada).

## Leyes y tiempo

El PID muestreado usa integración trapezoidal del error y filtro derivativo de primer orden con tiempo `Tf > 0`; el filtro se actualiza con el factor exacto `1-exp(-dt/Tf)`. El PID continuo expone el campo de estado interno para que el consumidor lo componga con la dinámica de planta. CtrlMov no integra el sistema. `Kaw` opcional implementa realimentación anti-windup por back-calculation. La saturación es componente a componente y se informa separando la acción no saturada de la aplicada.

LQR usa el modelo lineal aportado por el consumidor. CARE corresponde al caso continuo y DARE a matrices ya discretizadas para el período elegido por el consumidor. CtrlMov no discretiza el modelo ni presume equivalencia de costes continuos y discretos. La ley es `u = u_ref - K(x - x_ref)`. Para plantas no lineales, PID opera sobre los errores definidos por el adaptador; LQR es local al modelo lineal proporcionado. No se declara estabilidad global de una planta no lineal ni estabilidad bajo saturación sin hipótesis adicionales.

## Responsabilidad de proveedores

- NumAlg posee Schur, CARE, DARE y sus diagnósticos. CtrlMov llama NA-H04; no implementa solucionadores Riccati propios.
- EQUDIF formaliza el modelo de estado y sus entradas; no es una dependencia de compilación requerida por el núcleo CtrlMov.
- vMAR integra campos mediante su API existente. El consumidor puede componer estado aumentado a partir del campo de la planta y el campo PID continuo.
- DinDifMBody se conecta mediante adaptador opcional. El controlador no incorpora dinámica multicuerpo, cinemática, contacto ni integración temporal.
- GeoAlgSpa, CinEstArt, MLP, MLP.RL, Image, Prototypes y ADTR no son dependencias obligatorias.

## Exclusiones

No incluye planificación de trayectoria, optimización general, discretización universal, solución DAE, detección/contacto, control híbrido, identificación del sistema ni políticas aprendidas. La referencia se recibe del consumidor. LQR no resuelve seguimiento arbitrario de trayectorias: se requiere que el consumidor entregue estados/acciones de referencia compatibles.

## Unidades, memoria y errores

Las matrices son `double` contiguas en orden por filas. No se convierten unidades: cada caso debe declarar unidades compatibles para estado, salida, referencia, tiempo y acción. El tiempo se expresa en segundos si el modelo usa SI. No se mantiene estado global. Los datos son prestados por llamada; las salidas se escriben únicamente tras validar entradas y completar la operación. Se rechazan dimensiones nulas, punteros requeridos ausentes, límites invertidos y entradas no finitas. El agotamiento de memoria y el fallo/no convergencia de NA-H se reportan por separado.

## Criterios de análisis

Los diagnósticos acumulados registran integral temporal de norma cuadrática del error y esfuerzo aplicado, máximos de norma, duración, número de muestras y canales saturados. La estabilidad LQR se informa mediante el margen suministrado por NA-H04; la interpretación se limita al modelo lineal, costo y supuestos que satisfacen dicho contrato. No es garantía ante perturbaciones, saturación o incertidumbre no modeladas.
