# Experimental evidence / Evidencia experimental

## Trazabilidad de resultados

Los bancos archivados se conservan byte por byte. Las fases F2–F5 suman 1.016 comparaciones históricas reproducidas (345, 255, 104, 312); no se declaran nuevas sesiones de entrenamiento en su reproducción. F6: 70 filas y 12 escenarios científicos. F7: 72 campos de trayectoria, 15 comprobaciones SHA, 152 campos de persistencia y 10 rechazos. F8: 110 y 162 campos, 9 rechazos de contenedores. F9: 88 observaciones, 73 precedencias, 66 contrastes numéricos, 22 relaciones funcionales y 66 enlaces; la captura MLP–ML de 43 filas es un subconjunto de las 88. El entrenamiento MLP se ejecuta realmente, pero esa primera experiencia no constituye un oráculo completo independiente del optimizador.

| Experimento F9-Final | Registros | Precedencias | Resultado del protocolo |
|---|---:|---:|---|
| EQUDIF–MLP–RL | 285 | 48 | Recompensas iniciales −10.75205229 y −10.2; entrenadas −5.61621791 en ambos recorridos |
| Prototypes | 28 | 4 | Actualización/recalibración y rechazo de calibración obsoleta |
| MLP–ML meta-control | 98 | 24 | Pérdida final fija 1.1012352028; adaptativa 1.1422623688 |

Los 411 registros nuevos se preservan junto con el subconjunto MLP–ML en cuatro archivos. La red seleccionada tiene 210 nodos, 24 puntos, 198 relaciones sustentadas, 566 vinculaciones, 23 arcos y cinco componentes. 1.401 comprobaciones de Python, 3.477 de recuperación/metadatos y 18 campos ecosistémicos. RStudio: 1.332 campos numéricos reportados por el investigador. No sumar estos conteos como ensayos independientes; representan verificaciones de diferente cobertura. Se preservan los dos brazos de meta-control y ambos recorridos RL. Los resultados son evidencia del protocolo controlado, no superioridad universal.

## Ubicación y reproducción

- `evidencia/F2` a `F9_Final`: bancos originales y evidencias históricas.
- `evidencia/F9_Final/runs/linux-final` y `extended/linux-final`: banco de consumo archivado.
- `evidencia/F9_Final/runs/linux-f10-gate` y `extended/linux-f10-gate`: nueva ejecución F10 previa.
- `evidencia/F9_Final/runs/linux-release-100` y `extended/linux-release-100`: ejecución nativa nueva de consolidación.
- `evidencia/F10_Final`: registros de cierre, procedencia de línea base, logs de validación e informe de preservación.
- `reproducibility/vMAR_F9_Auditados`: fuentes originales requeridas por los consumidores con licencias; cinco huellas de grupos de productores y seis motores, no cinco motores.

Las variantes de versión se construyen en copias temporales: rechazo de cambio en perfil estricto, aceptación de variante compatible/versionada, rechazo numérico, fuentes ausentes y run_id duplicado. El mensaje de error en las pruebas negativas es evidencia esperada. Las identidades de ejecución no se reutilizan. Los manifiestos históricos son snapshots de las entregas anteriores y no deben comprobarse sobre archivos de presentación actualizados; use el manifiesto final para la distribución final.
