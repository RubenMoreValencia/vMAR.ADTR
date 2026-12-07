# ADTR-F9 Candidato — Integración observacional de motores

## Alcance y línea base

F8-Final aprobado (18/18 CTest macOS, 9 escenarios/162 campos R y Python). Esta entrega aditiva conserva la versión del núcleo 0.3.0 y ABI FFI 1.0. Ningún motor se incorpora como dependencia obligatoria ni se modifica su matemática. El contrato `engine_observation_v1` consume muestras escalares y artefactos suministrados por un productor. Cada canal tiene identidad, unidad, esquema y coordenada explícitos; un canal ausente no se inventa ni se rellena con cero. Las identidades se construyen con longitudes prefijadas de motor/revisión y objeto/canal. Para este banco, objeto identifica una entidad estable dentro del espacio del motor; el consumidor debe asignar identificadores sin colisiones entre experimentos. Los identificadores de registro deben ser únicos dentro del archivo. Los predecesores son explícitos; se rechazan cambios de motor/punto, ejecución, unidades o tipo de coordenada. No se presupone precedencia entre filas de un lote Bellman.

La API `vmar_adtr_engine_archive()` crea de forma transaccional un nuevo archivo F7 mediante las interfaces públicas. La evidencia consiste en los bytes exactos del registro emitido por el productor; su hash se calcula en la captura. Este contrato demuestra consistencia/recuperación de los bytes registrados, no autentica al productor ni certifica semánticamente la relación valor/artefacto para llamadas externas. El capturador TSV valida formato y utiliza los mismos campos de la línea como valores y evidencia. Los experimentos usan datos controlados (sintéticos) procesados por implementaciones nativas reales. No son resultados de campo. Las fuentes utilizadas se documentan por SHA-256, no por una firma ni certificación externa.

## Correspondencia con los contratos recuperados

| Motor (snapshot) | API pública | Observación | Coordenada | Registros |
|---|---|---|---|---:|
| vMAR 0.1.16 | vmar_step | estado de decaimiento RK4 | tiempo de modelo | 11 |
| vMAR.MLP 0.1.2 | vmar_mlp_train | pérdida MSE y norma de gradiente de la traza | estado confirmado (índice) | 22 |
| vMAR.ML 0.1.0 | vmar_ml_trace_*; vmar_ml_metrics_compute | proxy de energía y diferencia de pérdida | estado confirmado (índice) | 21 |
| vMAR.MLP.RL 0.0.1 | vmar_mlp_rl_bellman_targets | objetivo Bellman congelado | fila de lote, sin precedencia | 4 |
| vMAR.EQUDIF 0.2.0 | vmar_equdif_ffi_integrate; vmar_equdif_ffi_trajectory_copy_state | posición y velocidad | tiempo de modelo | 22 |
| vMAR.Prototypes 0.3.2 | vmar_proto_fit_new; vmar_proto_incremental_* | centroides de dos clases antes/después de actualización | revisión | 8 |
| vMAR.Image | no se encontró distribución C23 en los dos archivos fuente inspeccionados | no ejecutado | — | 0 |

Las fuentes son los snapshots de vMAR_Proyecto.zip y vMAR.Prototypes.zip aportados al proyecto, no una auditoría de la última versión remota. El manifiesto identifica 81 archivos de los motores utilizados y las fuentes de los consumidores. El script exige los hashes auditados en nuevas ejecuciones; no declara automáticamente equivalencia con versiones posteriores. `extract_f9_sources.py` recupera solo dichos archivos de los ZIP originales. Los motores no se redistribuyen dentro de este ZIP ADTR. Se compilan sus propias fuentes con Clang y se invocan sus APIs públicas, sin duplicar algoritmos. No se ejecutó toda la suite propia de cada motor.

## Protocolo intermotor

El consumidor MLP/ML ejecuta una trayectoria de entrenamiento MLP (semilla 42, arquitectura 2-3-2, RK4, 10 pasos nominales 0.05, cuatro ejemplos XOR). Traslada estados confirmados al observador ML y conserva la semántica del índice y de los canales. La norma de gradiente es la registrada por el motor, no se recalcula en ADTR; no se garantiza que cada traza describa una evaluación nueva del gradiente en ese mismo estado. El protocolo verifica la identidad algebraica E_k=L_k+0.1 G_k^2 sobre las muestras registradas. Se construyen 2 relaciones funcionales por cada uno de 11 estados, desde pérdida y gradiente hacia E, con tres evidencias de captura por relación. No se infiere acoplamiento ni causalidad. Se obtienen 33 nodos, 3 puntos de canal, 22 relaciones sustentadas, 66 vinculaciones de evidencia y 2 arcos distintos entre puntos. El contenedor se escribe y se recupera mediante F8-Final. Para el ámbito específico se fija universo referencial {controlled}, universo funcional {loss, gradient_norm, energy_proxy}; T=DR=DF=1 y CG=2/6. ED y RM son desconocidos. Pesos iguales exploratorios: intervalo [7/18,13/18]. El indicador no es una comparación de calidad de motores ni una medida de madurez de todo el ecosistema. La trazabilidad corresponde a los archivos de captura, no a toda la cadena de entrenamiento o a la validez experimental del conocimiento. El cálculo de recuperación de madurez compara dos lecturas independientes del mismo contenedor, no dos ejecuciones de motor.

## Reproducción y contrastación

- `cmake -S . -B build-f9 -DCMAKE_C_COMPILER=clang -DCMAKE_BUILD_TYPE=Release -DVMAR_ADTR_BUILD_SHARED=ON -DVMAR_ADTR_BUILD_TESTS=ON`
- `cmake --build build-f9 -j 4`
- `python3 scripts/validate_f9.py build-f9`: CTest, regresión histórica y reproducción de capturas archivadas (no ejecuta los productores).
- `python3 scripts/run_f9_engines.py build-f9 /ruta/vMAR_Proyecto /ruta/vMAR.Prototypes`: ejecuta los cinco consumidores nativos de seis motores. Python >=3.9, clang con C23/c2x. Si la versión local no coincide, utilice `extract_f9_sources.py` sobre los ZIP originales y las carpetas `engines` y `prototypes` resultantes.
- En RStudio, desde la raíz, `source("reference/run_in_RStudio_F9.R", encoding="UTF-8")` contrasta 66 resultados analíticos/algebraicos y reconstrucción de 88 observaciones, 73 precedencias y 22 relaciones. R no instalado en el entorno Linux de entrega: pendiente de ejecución externa. R usa los valores capturados de MLP como entradas, no constituye un oráculo independiente del optimizador MLP.

Python contrasta 88 registros recuperados, sus huellas y 73 precedencias, 66 comparaciones numéricas (11 decaimiento, 21 ML, 4 Bellman, 22 oscilador, 8 centroides), 22 relaciones y 66 enlaces de evidencia, SHA del contenedor y el intervalo de madurez. El descenso de pérdida MLP se observa en una ejecución, no se extrapola. La recuperación permite contrastar un registro por fila exacta; los manifiestos no contienen firmas. Los resultados R y Python no se suman como experimentos distintos.

## Límites y siguiente hito

Candidato inicial, no cierre de F9: faltan adaptación visual C23 (fuente no disponible), aprendizaje de una política RL completo en este contrato, meta-control dinámico, recalibración y decisiones de prototipos, vectores/representaciones no escalares, experimentos de degeneración, interacciones EQUDIF-RL e Image-Prototypes, contextos múltiples y escalabilidad. La prueba de RL actual solo ejecuta objetivos Bellman (la integración histórica F5 se conserva). No se atribuye causalidad a correlaciones ni se compara globalmente la madurez de motores heterogéneos. No se publicó GitHub. La incorporación futura deberá mantener adaptadores opcionales y la separación entre conocimiento aprendido, interpretación y control. La aceptación final requiere evidencias reales de todos los motores previstos, incluidos los que aún faltan.
