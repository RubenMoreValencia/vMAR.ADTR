# Validation report / informe de validación F10-Final

## Evidencia de línea base

HF1 aprobada por el investigador en macOS: CTest 24/24, regresión F2–F9, 89 símbolos históricos, 13/15 pruebas Python ejecutadas y dos omitidas por dependencias opcionales, consumidor R PASS, oráculo R F9 66 comprobaciones y F9-Final 1.332 campos, 411 registros, 198 relaciones y 18 campos ecosistémicos. La nueva ejecución HF1 repitió el protocolo con `mac-f10-hf1`; el oráculo R reportado usó `mac-f10`. Se archivan los registros comunicados, sin afirmar inspección directa de los archivos en el Mac.

## Ejecuciones nuevas

Los registros de este cierre se conservan en `evidencia/F10_Final/`. Los resultados y límites se detallan en los logs; la validación de instalación utiliza una biblioteca y CLI instalados en un prefijo temporal, no un enlace al árbol de desarrollo. El código científico, las pruebas y las referencias matemáticas HF1 se mantienen intactos; la modificación del Makefile incorpora las cinco fuentes nativas que faltaban en su lista histórica. La versión del producto es independiente de la versión CMake/kernel y de la ABI.

Criterios: CTest Release y Debug ASan/UBSan, regresión con nueva ejecución de motores, seis controles de versiones, preservación de 94 símbolos y handshake/SONAME, consumidores CMake instalados y wheel Python en venv limpio. Se distingue cada ejecución de la evidencia heredada. Las integraciones opcionales Python ML/RL no se certifican si los paquetes no están instalados. R no está disponible en el entorno Linux utilizado; la comprobación R reportada en macOS se conserva y la puerta `--require-r` permite exigirla en una nueva ejecución.

No se ha ejecutado `vMAR.Image` de forma nativa. No se afirma compatibilidad con Windows, todas las versiones macOS, todos los compiladores, ausencia universal de fallos, ni seguridad absoluta. Los sanitizadores del núcleo no cubren automáticamente cada consumidor externo de motores. SHA-256 verifica integridad, no autenticidad. No se ha publicado remotamente.
