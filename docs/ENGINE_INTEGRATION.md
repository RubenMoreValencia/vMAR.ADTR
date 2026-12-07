# Engine integration / incorporación de motores

El motor externo es responsable de sus operaciones, unidades, estados y decisiones. ADTR recibe observaciones y evidencias, no impone un algoritmo de aprendizaje. La integración se realiza como consumidor opcional de la API pública del productor; no se incorpora al enlace obligatorio del núcleo.

## Protocolo de admisión

1. Registrar nombre, revisión, huella SHA-256 de fuentes/cabeceras relevantes, licencia, compilador, configuración y run_id. Mantener los originales intactos. Distinguir `strict_replay_v1`, `versioned_experiment_v1`, `contract_compatible_v1`. Un contrato compatible certifica solo el protocolo probado.
2. Definir el punto referencial y su identidad, esquema (incluido orden de componentes), unidades, contexto, naturaleza, representación, rol y función. Coordenadas físicas, iteraciones, revisiones, eventos categóricos y transformaciones conservan su propio significado. No inventar pérdidas ni valores numéricos para categorías.
3. Capturar bytes de evidencia desde el productor, registrar origen y justificación. En `vmar_adtr_engine_sample_v2` declarar `engine`, `revision`, `fingerprint`, `observation`, `coordinate_unit`, `evidence`, `evidence_size`. La función `vmar_adtr_engine_archive_v2` crea un archivo F7. Consultar cabeceras y contratos para requisitos y ownership. Precedencias deben ser explícitas, no inferidas del orden de las filas.
4. Contrastar valores y estructura mediante oráculo independiente, probar ausencia, incoherencia y casos de rechazo, conservar recibos e identidades. Persistir/recuperar mediante las APIs F7/F8.
5. Declarar relaciones solo con justificación y evidencias elegibles. Mantener posibles conflictos e indeterminación. Construir la proyección relacional y universos de madurez explícitos, sin forzar conectividad.
6. Ejecutar regresión del núcleo y documentar lo que se probó, lo pendiente y los límites de extrapolación. La suma de pruebas no sustituye la validación experimental del nuevo motor.

Ejemplos reales: `adapters/f9_final/equdif_rl.c`, `mlp_meta.c`, `prototypes_recal.c`, `ecosystem.c`; ver [F9_FINAL](F9_FINAL.md). `vMAR.Image` no dispone aquí de fuentes C23 recuperadas; no se ha simulado su funcionamiento. Su futura integración será una extensión independiente. No modifique los hashes esperados para aceptar fuentes distintas ni ejecute código de productores no confiables sin aislamiento.
