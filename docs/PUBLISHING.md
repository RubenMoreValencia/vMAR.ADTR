# vMAR.ADTR — source repository publication / publicación del repositorio

## English: release boundary

The C23 kernel is **0.3.0**, the public FFI ABI is **1.0**, and the Python
source wrapper is **0.3.0.dev2**. It is legitimate to publish this source
repository with those versions; do **not** describe the Python wrapper as a
PyPI release or claim that platform binaries are included. All newly written
source in this folder is distributed under [MIT](../LICENSE).

Before uploading to the researcher's GitHub repository:

1. Keep the root [`README.md`](../README.md) and
   [`README.es.md`](../README.es.md), API guides in both languages, `LICENSE`,
   `CITATION.cff`, `CHANGELOG.md`, public headers, tests, reference oracles and
   executable examples.
2. Build and test from a clean working directory: CMake + CTest, `make check`,
   `make shared`, and the installed CMake consumer. Run Python `unittest` with
   `VMAR_ADTR_LIBRARY_PATH` set. The genuine RL integration requires optional
   native `vMAR.MLP.RL` and `vMAR.ML` packages. The researcher has now
   confirmed macOS AppleClang `Release` build and CTest **6/6 PASS**;
   native tests explicitly preserve assertions when `NDEBUG` is set.
3. Preserve the researcher's Mac/RStudio validation records: F2 (345), F3
   (255), F4 (104), and F5 (312) oracle results. F5 has 11/11 Python tests,
   150 states, six runs and 21 SHA-256 entries. The full raw logs/evidence
   live in the local `evidencia/` tree and are **not** automatically bundled
   in a source-only distribution; decide separately whether to publish them.
4. Keep `ADTR.DSNeuralRNAS` R sources **outside** this C23 repository. They
   remain the independent historical oracle and are selected in RStudio when
   validating; their license must be considered independently.
5. Inspect the upload preview before publishing: exclude build directories,
   virtual environments, caches, macOS artifacts, and generated binaries.
   `evidencia/` is ignored by default because it may contain local absolute
   paths, environment details and large generated data.
6. Choose the public GitHub repository name, description, and release tag
   yourself. If publishing a tagged release, add its actual release date to
   `CITATION.cff`; no date is pre-declared. **No remote repository, tag,
   GitHub release, PyPI publication, or upload is performed by this package.**

Suggested short description: "vMAR.ADTR — MIT-licensed C23 observational
transformational-referential analysis library; stable FFI 1.0 and Python
consumer; historically validated with independent R oracles."

## Español: límites de la publicación

El núcleo C23 corresponde a **0.3.0**, la ABI FFI pública a **1.0** y el
consumidor Python a **0.3.0.dev2**. Es posible publicar el **código fuente**
del repositorio con esas versiones; no debe confundirse con una distribución
ya disponible en PyPI ni con binarios para todos los sistemas operativos.

Antes de subir la carpeta a GitHub:

1. Conservar ambos README, las dos guías de API, licencia MIT, cita, historial,
   cabeceras, pruebas, oráculos y ejemplos C23/Python.
2. Comprobar CMake, CTest, `make check`, biblioteca compartida, consumidor
   CMake instalado y pruebas Python. Las integraciones con `vMAR.ML` y
   `vMAR.MLP.RL` son **opcionales**, pero fueron validadas para F4–F5.
   Rubén confirmó compilación AppleClang en modo `Release` y **CTest 6/6
   PASS**; las aserciones de las pruebas permanecen activas en ese modo.
3. Conservar los resultados originales de RStudio: F2 (345), F3 (255), F4
   (104) y F5 (312). F5 cuenta con Python 11/11, 150 estados, seis trayectorias
   y 21 huellas SHA-256. Los registros completos de `evidencia/` permanecen
   en el Mac; no están incluidos automáticamente en el paquete de fuentes.
4. Mantener el proyecto histórico R `ADTR.DSNeuralRNAS` **independiente**.
   Sus módulos no se redistribuyen aquí y su licencia se revisa por separado.
5. Revisar la vista previa de GitHub para no incluir `build/`, entornos
   virtuales, cachés ni rutas locales. Los informes de `evidencia/` pueden
   publicarse por separado, si Rubén decide retirar previamente información
   local de las rutas y sesiones.
6. Rubén realizará personalmente la publicación y, si procede, la etiqueta
   de versión; al publicar una versión etiquetada, agregará la fecha real a
   `CITATION.cff`. **Este entregable no realiza ninguna operación remota.**

La publicación del núcleo no depende de abrir una fase adicional de síntesis
científica: los estudios posteriores de aplicabilidad se pueden realizar a
través de las interfaces del ecosistema ya publicadas.
