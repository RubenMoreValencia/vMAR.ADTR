# vMAR.ADTR — Aprendizaje Dinámico Transformacional-Referencial en C23

**ADTR-F2–F5 validados independientemente en macOS con C23 y RStudio · Núcleo C23 0.3.0 · ABI FFI estable 1.0 · Licencia MIT**

Biblioteca científica C23 de trazabilidad y lectura transformacional-referencial. Implementa un núcleo independiente para las matrices **M(p)**, las transformaciones **K(p)**, métricas referenciales/transformacionales, índice exploratorio de complejidad y relaciones de red **G_ADTR**.

ADTR **no entrena modelos, no predice y no interviene** automáticamente. Las etiquetas `emergencia_funcional`, `no_reducibilidad` y las medidas de centralidad son lecturas metodológicas bajo reglas explícitas, no pruebas causales.

## Inicio rápido para consumidores

| Uso | Interfaz | Ejemplo |
| --- | --- | --- |
| Proyecciones M(p), transformaciones K(p), métricas y redes | `include/vmar_adtr/adtr.h` | `examples/c/01_referential_network.c` |
| Dinámica y acoplamiento observacional | `include/vmar_adtr/dynamics.h` | `examples/c/02_dynamic_coupling.c` |
| API estable para otros lenguajes | `include/vmar_adtr/ffi.h` | `examples/consumer_cmake/main.c` |
| Python sobre C23 | `vmar_adtr.analyze()` | `examples/python/01_direct_dynamics.py` |
| Lectura opcional de trazas `vMAR.ML` | `from_vmar_ml_trace()` | `examples/python/02_vmar_ml_real_learning.py` |
| Auditoría opcional de `vMAR.MLP.RL` | `FrozenBellmanProbe` | `examples/python/03_fitted_q_adtr_f5.py` |

La [**guía de uso de la API en español**](docs/API_USAGE.es.md) contiene la
instalación, llamadas C23, integración desde Python, gestión de memoria y
consumo desde otro proyecto CMake. También están la
[guía inglesa](docs/API_USAGE.md), el [README principal en inglés](README.md)
y la [lista previa a publicación](docs/PUBLISHING.md).

En macOS, para utilizar únicamente el núcleo ADTR desde Python:

```bash
make check
make shared
python3 -m venv .venv-adtr
source .venv-adtr/bin/activate
python -m pip install -e ./python
export VMAR_ADTR_LIBRARY_PATH="$PWD/build/libvmar_adtr.dylib"
python examples/python/01_direct_dynamics.py
```

En Linux, la variable apunta a `build/libvmar_adtr.so`. Las dependencias
`vMAR.ML` y `vMAR.MLP.RL` son **opcionales** y solo necesarias para sus
integraciones correspondientes. R se conserva como **oráculo independiente**;
no es necesario para ejecutar la biblioteca C23 ni sus consumidores Python.

## 1. Alcance verificable de F2

- Implementados: modelo C con propiedad profunda de cadenas UTF-8, validación y sellado; cardinalidad y filas de M(P); clasificación histórica de los pares dirigidos K(p); índices por punto, resumen transformacional, complejidad con pesos y contexto; red dirigida con pesos y centralidades.
- Disponibles: biblioteca estática `.a`, biblioteca compartida opcional `.dylib`/`.so`, CMake, Makefile, pruebas C, exportación CSV y oráculo R.
- Implementados en F3: lectura dinámica observacional de Nivel 4 y acoplamiento interpretado exploratorio de Nivel 5, con perfil histórico R y trazabilidad de origen mediante etiquetas externas.
- Implementados y validados en F4: API FFI C23 de versión estable, paquete Python `vmar-adtr`, adaptador observacional para trazas `vMAR.ML` M01 y comparación independiente R del aprendizaje ejecutado.
- Validado en F5: lectura de aprendizaje `vMAR.MLP.RL` mediante banco de Bellman fijo, norma real de gradiente C23, traza M01 y análisis ADTR; paridad con el oráculo R original (312 registros y seis trayectorias).
- Aún posibles como trabajo futuro, **sin condicionar esta publicación**: distribución en PyPI, consumidores adicionales y extensiones interventivas separadas y verificables. Las relaciones dinámicas no son inferencias causales.
- El oráculo compara el **núcleo funcional**, no todas las funciones auxiliares de los diez módulos R.

## 2. Pruebas en macOS / Lion C

Descarga y descomprime la carpeta `vMAR.ADTR`. Abre esa carpeta como proyecto en CLion o su terminal. Las instrucciones asumen que el directorio de trabajo es la raíz `vMAR.ADTR`.

```bash
mkdir -p evidencia/F2
set -o pipefail

cmake -S . -B build-vmar-adtr -DCMAKE_BUILD_TYPE=Debug -DVMAR_ADTR_BUILD_SHARED=ON 2>&1 | tee evidencia/F2/01-cmake.log
cmake --build build-vmar-adtr 2>&1 | tee evidencia/F2/02-compilacion.log
ctest --test-dir build-vmar-adtr --output-on-failure 2>&1 | tee evidencia/F2/03-ctest.log
make check 2>&1 | tee evidencia/F2/04-make-check.log
make shared 2>&1 | tee evidencia/F2/05-shared.log
make build/example_adtr_f2
./build/example_adtr_f2
make emit
wc -l build/adtr_f2_c.csv
```

El último comando confirma que el archivo de resultados de C23 está disponible. `make emit` escribe `build/adtr_f2_c.csv`; **no significa todavía que haya pasado el oráculo R**.

Comprueba instalación aislada:

```bash
cmake --install build-vmar-adtr --prefix "$PWD/build-vmar-adtr/stage" 2>&1 | tee evidencia/F2/08-instalacion.log
find build-vmar-adtr/stage -type f
```

## 3. Validación independiente en RStudio R

La librería original en R puede estar en otra carpeta; **no necesitas moverla ni mezclarla con el proyecto C**. Se usa la implementación original `ADTR.DSNeuralRNAS/R` y no una copia traducida desde C.

Ejecuta en la consola RStudio:

```r
setwd("/Users/rubenmorevalencia/Desktop/vMAR_Proyecto/vMAR.ADTR")

stopifnot(file.exists("build/adtr_f2_c.csv"))

source(
  "reference/run_in_RStudio_F2.R",
  encoding = "UTF-8"
)
```

**Ajusta `setwd()`** a la ubicación real donde hayas descomprimido la carpeta. El script abrirá un selector. Elige:

```text
ADTR.DSNeuralRNAS/R/01_validacion_adtr.R
```

El programa localizará automáticamente los demás archivos originales `R/02`–`R/08`, reconstruirá el caso con las funciones de R y comparará todos los registros C23 por identificador, categoría, justificación y número.

**Resultado esperado, si la ejecución de ambos sistemas coincide:**

```text
R-C23 independent ADTR-F2 oracle PASS, records=..., points=4, projections=14, K(y)=20, edges=12, profile=legacy_r_0_1_0

Codigo de salida: 0
```

Si existe discrepancia, el oráculo indica claves faltantes, textos diferentes o valores numéricos distintos y produce código de salida no cero. No debe registrarse F2 como cerrado hasta completar esta prueba.

## 4. Archivo de evidencia

Tras el PASS de R, ejecuta nuevamente en Lion C, aportando la ruta real a la biblioteca R original como argumento:

```bash
sh scripts/sha256_f2.sh "/Users/rubenmorevalencia/Desktop/SYJ/ADTR.DSNeuralRNAS"
```

Si la ruta R fuera diferente, sustitúyela por la verdadera. El script verifica su existencia antes de calcular `evidencia/F2/09-sha256.txt`. La evidencia consiste en logs de CMake, compilación, CTest, Make, biblioteca compartida, comparación R, sesión RStudio, instalación y hashes.

## 5. Contratos de programación

Cabecera principal: `include/vmar_adtr/adtr.h`.

- **Propiedad:** `vmar_adtr_model_append()` copia las cadenas de entrada; `vmar_adtr_model_release()` libera el objeto. Las vistas de lectura comparten punteros propios del objeto y no sobreviven a su liberación.
- **Inmutabilidad:** `vmar_adtr_model_seal()` congela el conjunto. Las métricas y redes requieren datos sellados; ningún cálculo modifica entradas ni controla procesos de entrenamiento.
- **Identidad:** todas las proyecciones con el mismo `point` conservan ese identificador. Varias proyecciones pueden pertenecer al mismo sistema.
- **Compatibilidad R:** el orden de K(p) sigue `expand.grid(origen, destino)` de R sin la diagonal. Los pesos y clases se conservan bajo `legacy_r_0_1_0`.
- **Estados:** se distingue error de argumentos, memoria, overflow, objeto no sellado, punto inexistente, evidencia insuficiente y problema numérico.
- **Complejidad:** `single_point_basis=1` corresponde a normalizar el punto individual como en el flujo R original. El modo colección usa los máximos del conjunto y debe declararse al comparar estudios.

El contrato extendido y el alcance real del port se detallan en [F2_CONTRACTS_AND_VALIDATION.md](docs/F2_CONTRACTS_AND_VALIDATION.md).

## 6. Fuentes, licencia y publicación

- Fuente científica: libro *ADTR-DSNeuralRNAS* de Rubén Alexander More Valencia (2026).
- Oráculo externo: `ADTR.DSNeuralRNAS` versión R `0.1.0` aportada por el investigador.
- Licencia del nuevo proyecto C: **MIT**.
- La copia original R tiene campos de metadatos de paquete pendientes de revisión; este bundle no los modifica.
- Esta versión no debe publicarse como validación empírica de causalidad ni como traslado completo de Nivel 4–5.

**Estado F2:** CMake/AppleClang, CTest 2/2, Make y oráculo R–C23 (345 registros) PASS según evidencia comunicada por Rubén. **F3:** CTest 4/4, Make y R–C23 (255 registros) PASS; hashes y figura documentados. **F4:** Mac CTest 6/6, Python 8/8 y R–C23 (104 registros) PASS; 20 hashes documentados por Rubén. **F5:** integración real `vMAR.MLP.RL`, Python 11/11 PASS, oráculo R–C23 PASS (312 registros, 150 estados, seis trayectorias), figura dinámica generada y **21 huellas SHA-256**. **Publicación:** compilación CMake `Release` con AppleClang y CTest **6/6 PASS**, con aserciones de prueba activas, e instalación/consumo externo de la API FFI 1.0 confirmados. Se trata de validaciones reproducibles de estos escenarios, no de inferencia causal ni de generalización empírica universal.

---

## 7. ADTR-F3 — Dinámica y acoplamiento contextual

F3 agrega `include/vmar_adtr/dynamics.h` y `src/dynamics.c`, sin alterar las reglas F2. Usa trazas externas de `loss`, `grad_norm`, `eta`, con etiquetas de procedencia (`run_id`, `variable_id`, `dataset_id`, `source_engine`) y analiza las variaciones entre iteraciones.

El Nivel 4 caracteriza coordinación, correlación y estabilización; el Nivel 5 integra una regla de producto rezagado, consistencia conjunta y regresión exploratoria. Las clases preservan `R/09_dinamica_acoplamiento_adtr.R` del proyecto original y **no ordenan intervenciones ni prueban causalidad**.

### En Lion C / CLion

Desde la raíz `vMAR.ADTR`:

```bash
mkdir -p evidencia/F3
set -o pipefail

cmake -S . -B build-vmar-adtr -DCMAKE_BUILD_TYPE=Debug -DVMAR_ADTR_BUILD_SHARED=ON 2>&1 | tee evidencia/F3/01-cmake.log
cmake --build build-vmar-adtr 2>&1 | tee evidencia/F3/02-compilacion.log
ctest --test-dir build-vmar-adtr --output-on-failure 2>&1 | tee evidencia/F3/03-ctest.log
make check 2>&1 | tee evidencia/F3/04-make-check.log
make shared 2>&1 | tee evidencia/F3/05-shared.log
make emit-f3
wc -l build/adtr_f3_c.csv
make build/example_adtr_f3
./build/example_adtr_f3
```

El CSV F3 esperado tiene **256 líneas** (255 registros más encabezado), distribuidos en tres escenarios deliberadamente distintos: trayectoria original, oscilación y secuencia corta constante. Esta última conserva explícitamente una regresión no calculable.

### En RStudio R

```r
setwd("/Users/rubenmorevalencia/Desktop/vMAR_Proyecto/vMAR.ADTR")
stopifnot(file.exists("build/adtr_f3_c.csv"))
source("reference/run_in_RStudio_F3.R", encoding = "UTF-8")
```

Selecciona el archivo **original externo** `ADTR.DSNeuralRNAS/R/01_validacion_adtr.R`. El oráculo encontrará los módulos originales R/01–09 y contrastará 255 registros. Esa equivalencia ya fue comprobada en RStudio por Rubén al cerrar F3.

Tras obtenerlo, puedes generar una figura reproducible **sin librerías R adicionales**:

```r
source("reference/plot_in_RStudio_F3.R", encoding = "UTF-8")
```

La figura se guardará en `evidencia/F3/08-dinamica-adtr.png`: variaciones de pérdida, gradiente y tasa más asociación del producto previo con mejora de pérdida.

Finalmente en Lion C, usando la ruta real al proyecto R:

```bash
sh scripts/sha256_f3.sh "/Users/rubenmorevalencia/Desktop/SYJ/ADTR.DSNeuralRNAS"
```

Consulta [los contratos F3](docs/F3_CONTRACTS_AND_VALIDATION.md). Se conserva una advertencia explícita: la coincidencia de dos direcciones `estable` cuenta como coordinación en el R histórico, aunque no haya movimiento; la etiqueta debe leerse dentro de ese contrato, no como prueba automática de dinámica efectiva.

---

## 8. ADTR-F4 — API C23, Python y trazas observacionales reales de aprendizaje

F4 añade `include/vmar_adtr/ffi.h` y `src/ffi.c`, **ABI 1.0**. La API publica funciones de versión, capacidades, lectura de métricas y etiquetas, y liberación de identificadores opacos. Python no necesita conocer la estructura interna de C.

El paquete `python/` puede analizar directamente una trayectoria o leer estados confirmados del núcleo M01 de `vMAR.ML`. La segunda ruta mantiene dos bibliotecas independientes: la traza original permanece bajo responsabilidad de vMAR.ML; ADTR solo copia los indicadores para evaluarlos.

### 8.1. Lion C — compilar y probar F4

```bash
mkdir -p evidencia/F4
set -o pipefail

cmake -S . -B build-vmar-adtr -DCMAKE_BUILD_TYPE=Debug -DVMAR_ADTR_BUILD_SHARED=ON 2>&1 | tee evidencia/F4/01-cmake.log
cmake --build build-vmar-adtr 2>&1 | tee evidencia/F4/02-compilacion.log
ctest --test-dir build-vmar-adtr --output-on-failure 2>&1 | tee evidencia/F4/03-ctest.log
make check 2>&1 | tee evidencia/F4/04-make-check.log
make shared 2>&1 | tee evidencia/F4/05-shared.log
```

La validación CTest debe registrar **6/6 pruebas** (F2, F3 y F4, en versiones estática y compartida). `make check` ejecuta las tres suites C.

### 8.2. Python — instalación independiente y comparación con vMAR.ML

Las rutas mostradas asumen que `vMAR.ADTR` y `vMAR.ML` son carpetas hermanas dentro de `vMAR_Proyecto`. Si están separadas, utiliza la ruta completa real a `vMAR.ML/python` y a su biblioteca compilada.

```bash
python3 -m venv .venv-f4
source .venv-f4/bin/activate

export VMAR_ADTR_LIBRARY_PATH="$PWD/build/libvmar_adtr.dylib"
export VMAR_ML_LIBRARY_PATH="$(cd ../vMAR.ML && pwd)/build/libvmar_ml.dylib"

python -m pip install -e ./python
python -m pip install -e ../vMAR.ML/python

python -m unittest discover -s python/tests -v 2>&1 | tee evidencia/F4/06-python-unittest.log
python examples/python/01_direct_dynamics.py
python examples/python/02_vmar_ml_real_learning.py --out-dir evidencia/F4 2>&1 | tee evidencia/F4/07-python-m01.log
```

El ejemplo de integración ejecuta **dos aprendizajes por descenso de gradiente sobre cuatro observaciones sintéticas**, registra nueve estados y ocho intentos confirmados en `vMAR.ML` para cada caso, y utiliza los estados reales de M01 como entrada a ADTR. Produce:

- `evidencia/F4/learning_f4.csv`: 18 estados de aprendizaje ejecutado.
- `evidencia/F4/native_f4.csv`: 104 resultados leídos mediante la API C23.

El objetivo es demostrar interoperabilidad y reproducibilidad; no son datos clínicos ni de producción. La norma del gradiente se calcula directamente desde la función objetivo, sin sustituirla por un indicador diferente.

### 8.3. RStudio R — oráculo externo independiente

```r
setwd("/Users/rubenmorevalencia/Desktop/vMAR_Proyecto/vMAR.ADTR")
stopifnot(file.exists("evidencia/F4/learning_f4.csv"))
stopifnot(file.exists("evidencia/F4/native_f4.csv"))
source("reference/run_in_RStudio_F4.R", encoding = "UTF-8")
```

Selecciona el archivo R original `ADTR.DSNeuralRNAS/R/01_validacion_adtr.R`. El oráculo utiliza los módulos R/01–09 para recalcular los 104 indicadores sobre los 18 estados realmente exportados; C y Python no vuelven a implementar las reglas R.

**Resultado esperado si se verifica la equivalencia:** `R-C23 independent ADTR-F4 M01 integration oracle PASS, records=104, runs=2` y código de salida 0.

### 8.4. Evidencia de integridad

Después de la ejecución RStudio, en Lion C:

```bash
sh scripts/sha256_f4.sh "/Users/rubenmorevalencia/Desktop/SYJ/ADTR.DSNeuralRNAS" "/Users/rubenmorevalencia/Desktop/vMAR_Proyecto/vMAR.ML"
```

La publicación posterior puede realizarse subiendo esta carpeta completa a un repositorio nuevo. **No se ha creado, modificado ni publicado ningún repositorio remoto ni paquete PyPI automáticamente.** Consulta [los contratos de ABI, trazabilidad y validación F4](docs/F4_CONTRACTS_AND_VALIDATION.md) y [la guía Python](python/README.md).

---

## 9. ADTR-F5 — Trayectorias reales de `vMAR.MLP.RL` y contraste transformacional

F5 incorpora el observador `FrozenBellmanProbe` y un estudio de aprendizaje
**ejecutado por el motor C23 real de `vMAR.MLP.RL`**. Compara sincronización
de la red objetivo cada **2 frente a 8** actualizaciones, con las semillas
`21, 37, 51` y el escenario nativo `factory`. Cada pareja conserva la misma
arquitectura, experiencia de entrenamiento, banco de evaluación y parámetros
iniciales. Son seis trayectorias de 25 estados confirmados (150 estados).

La pérdida y la norma del gradiente se obtienen de `Network.loss_gradient()`
sobre objetivos de Bellman **congelados antes del entrenamiento**. El TD-RMSE
se registra separadamente; no se inventa ni se sustituye por un gradiente.
El registro incluye preferencias greedy, separación Q, sincronizaciones de
objetivo y parámetros completos de M01. ADTR conserva sus reglas de Nivel 4–5.

### 9.1. En Lion C / CLion y Python

La disposición sugerida es que `vMAR.ADTR`, `vMAR.ML`, `vMAR.MLP.RL`,
`vMAR.MLP` y `vMAR` sean carpetas hermanas. Instala o compila antes los
proyectos `vMAR` y `vMAR.MLP` según sus propias instrucciones.

Desde `vMAR.ADTR`:

```bash
mkdir -p evidencia/F5
set -o pipefail

cmake -S ../vMAR.MLP.RL/C23 -B ../vMAR.MLP.RL/build-vmar-mlp-rl \
  -DCMAKE_BUILD_TYPE=Debug -DVMAR_MLP_RL_BUILD_SHARED=ON \
  -DVMAR_MLP_RL_MLP_SOURCE_DIR="$(cd ../vMAR.MLP && pwd)" \
  2>&1 | tee evidencia/F5/01-cmake-rl.log

cmake --build ../vMAR.MLP.RL/build-vmar-mlp-rl \
  2>&1 | tee evidencia/F5/02-compilacion-rl.log

ctest --test-dir ../vMAR.MLP.RL/build-vmar-mlp-rl --output-on-failure \
  2>&1 | tee evidencia/F5/03-ctest-rl.log

make check 2>&1 | tee evidencia/F5/04-make-check-adtr.log
make shared 2>&1 | tee evidencia/F5/05-shared-adtr.log

python3 -m venv .venv-f5
source .venv-f5/bin/activate

export VMAR_ADTR_LIBRARY_PATH="$PWD/build/libvmar_adtr.dylib"
export VMAR_ML_LIBRARY_PATH="$(cd ../vMAR.ML && pwd)/build/libvmar_ml.dylib"
export VMAR_MLP_RL_LIBRARY="$(cd ../vMAR.MLP.RL && pwd)/build-vmar-mlp-rl/libvmar_mlp_rl.dylib"

python -m pip install -e ./python
python -m pip install -e ../vMAR.ML/python
python -m pip install -e ../vMAR.MLP.RL/python

python -m unittest discover -s python/tests -v \
  2>&1 | tee evidencia/F5/06-python-unittest.log

python examples/python/03_fitted_q_adtr_f5.py --out-dir evidencia/F5 \
  2>&1 | tee evidencia/F5/07-aprendizaje-rl.log
```

Los archivos esperados son `learning_f5.csv` (150 estados), `monitor_f5.csv`
(150 mediciones intermedias), `summary_f5.csv` (6 casos), `native_f5.csv`
(312 indicadores/etiquetas) y `manifest_f5.json`. **Son resultados esperados,
no pruebas declaradas como PASS antes de ejecutarse.**

### 9.2. En RStudio R: oráculo independiente y figura dinámica

```r
setwd("/Users/rubenmorevalencia/Desktop/vMAR_Proyecto/vMAR.ADTR")
stopifnot(file.exists("evidencia/F5/native_f5.csv"))
source("reference/run_in_RStudio_F5.R", encoding = "UTF-8")
source("reference/plot_in_RStudio_F5.R", encoding = "UTF-8")
```

Selecciona la implementación **original externa**
`ADTR.DSNeuralRNAS/R/01_validacion_adtr.R`. El oráculo R/09 evaluará los
150 estados exportados y contrastará **312 valores/etiquetas** con C23.
La figura mostrará cuatro indicadores a lo largo del entrenamiento, con las
tres semillas visibles y las medias por configuración.

Al obtener el `PASS`, en Lion C:

```bash
sh scripts/sha256_f5.sh \
  "/Users/rubenmorevalencia/Desktop/SYJ/ADTR.DSNeuralRNAS" \
  "/Users/rubenmorevalencia/Desktop/vMAR_Proyecto/vMAR.ML" \
  "/Users/rubenmorevalencia/Desktop/vMAR_Proyecto/vMAR.MLP.RL"
```

Consulta [los contratos y el protocolo de F5](docs/F5_RL_CONTRACTS_AND_VALIDATION.md).
La clasificación de ADTR es **observacional y exploratoria**: una etiqueta
de acoplamiento fuerte no significa por sí sola que un agente aprendió una
política mejor. Se conservan las series intermedias para estudiar ambas
posibilidades sin modificar retrospectivamente este contraste.
