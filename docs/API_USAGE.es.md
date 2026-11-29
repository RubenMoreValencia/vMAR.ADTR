# API de vMAR.ADTR — instalación e integración (español)

Esta guía corresponde al **núcleo C23 0.3.0 / ABI FFI estable 1.0** y al
adaptador Python **`vmar-adtr` 0.3.0.dev2**. El paquete Python sigue siendo
una versión preliminar distribuida como código fuente: su instalación **no
incluye** automáticamente el binario C23.

La biblioteca observa estados de aprendizaje confirmados y analiza sus
relaciones transformacionales sin entrenar ni modificar políticas. Conserva
las reglas históricas del perfil R `legacy_r_0_1_0`.

## 1. Compilación e instalación

Desde la raíz de `vMAR.ADTR`:

```bash
cmake -S . -B build-vmar-adtr -DCMAKE_BUILD_TYPE=Release -DVMAR_ADTR_BUILD_SHARED=ON
cmake --build build-vmar-adtr
ctest --test-dir build-vmar-adtr --output-on-failure
cmake --install build-vmar-adtr --prefix "$PWD/build-vmar-adtr/stage"
```

Alternativamente, `make check` y `make shared` construyen y comprueban la
biblioteca con el compilador C23 local. En macOS se genera `.dylib`; en Linux,
`.so`. La instalación CMake ofrece `vmar_adtr::static` y, si está habilitada,
`vmar_adtr::shared`.

## 2. Consumo desde otro proyecto C/C++ mediante CMake

El ejemplo `examples/consumer_cmake/` utiliza exclusivamente la cabecera
pública instalada `vmar_adtr/ffi.h`, sin importar fuentes internas, Python o R.

```bash
cmake -S examples/consumer_cmake -B build-vmar-adtr/consumer \
  -DCMAKE_PREFIX_PATH="$PWD/build-vmar-adtr/stage"
cmake --build build-vmar-adtr/consumer
./build-vmar-adtr/consumer/adtr_external_consumer
```

La integración básica para otro `CMakeLists.txt` es:

```cmake
find_package(vmar_adtr 0.3 CONFIG REQUIRED)
target_link_libraries(tu_aplicacion PRIVATE vmar_adtr::static)
```

El ejemplo verifica ABI 1.0, envía cinco observaciones, obtiene una métrica,
lee una etiqueta UTF-8 utilizando la consulta previa de tamaño y libera el
identificador opaco. También puede ejecutarse desde la raíz:

```bash
make build/example_adtr_ffi
./build/example_adtr_ffi
```

## 3. Consumo desde Python

```bash
python3 -m venv .venv-adtr
source .venv-adtr/bin/activate
python -m pip install -e ./python
export VMAR_ADTR_LIBRARY_PATH="$PWD/build/libvmar_adtr.dylib"
python examples/python/01_direct_dynamics.py
python -m unittest discover -s python/tests -v
```

Esta secuencia usa **macOS**. En Linux, la variable debe apuntar al archivo
compartido con extensión `.so`.

Ejemplo mínimo desde un motor externo:

```python
from vmar_adtr import Sample, analyze

estados = [
    Sample(1, 0.12, 0.90, 0.10),
    Sample(2, 0.08, 0.65, 0.10),
    Sample(3, 0.05, 0.40, 0.08),
    Sample(4, 0.03, 0.22, 0.08),
    Sample(5, 0.02, 0.10, 0.05),
]

with analyze(
    estados,
    run_id="ejecucion-externa",
    variable_id="loss",
    dataset_id="mis-datos",
    source_engine="otro-motor",
) as resultado:
    print(resultado.metric("relative_loss_reduction"))
    print(resultado.text("coupling_class"))
    copia = resultado.snapshot()  # Datos propios, válidos tras el cierre.
```

`analyze()` requiere **cuatro estados como mínimo**. Cada estado aporta
cuatro números finitos: `(iteration, loss, gradient_norm, eta)`; pueden
representarse como `Sample` o tupla. Se respeta el orden entregado, sin
reordenamiento automático. Los campos de procedencia son obligatorios.
La norma de gradiente debe corresponder al objetivo declarado: no se
sustituye por TD-RMSE. La construcción `with` libera el resultado nativo.

## 4. Integraciones opcionales del ecosistema

### `vMAR.ML` — trazas M01

Requiere instalar y cargar **por separado** la biblioteca y el adaptador
Python de `vMAR.ML`. Tras sellar una traza M01:

```python
from vmar_adtr import from_vmar_ml_trace

with from_vmar_ml_trace(traza_sellada, clock="learning_time") as analisis:
    print(analisis.metric("regression_r2"))
    print(analisis.text("level5_decision"))
```

El adaptador copia observaciones y procedencia; no modifica la traza.
Los campos `loss`, `gradient_norm`, `eta` y reloj deben estar disponibles.
Ejemplo íntegro: `examples/python/02_vmar_ml_real_learning.py`.

### `vMAR.MLP.RL` — aprendizaje real de Q

Esta es otra dependencia **opcional**. `FrozenBellmanProbe` observa una
pérdida con objetivos Bellman fijos y su verdadero gradiente calculado por
C23; conserva TD-RMSE como indicador diferente. El experimento de seis
trayectorias se encuentra en
`examples/python/03_fitted_q_adtr_f5.py`, documentado mediante
[`F5_RL_CONTRACTS_AND_VALIDATION.md`](F5_RL_CONTRACTS_AND_VALIDATION.md).

## 5. Contrato FFI para otros lenguajes

`include/vmar_adtr/ffi.h` ofrece una frontera de interoperabilidad que puede
consumirse desde lenguajes capaces de llamar funciones C:

| Función | Uso |
| --- | --- |
| `vmar_adtr_ffi_abi_version()` | Comprobación de ABI: 16 bits mayores y 16 menores |
| `vmar_adtr_ffi_features()` | Capacidades disponibles |
| `vmar_adtr_ffi_analyze(...)` | Analizar filas planas de cuatro `double` |
| `vmar_adtr_ffi_metric(...)` | Leer métricas numéricas por clave |
| `vmar_adtr_ffi_copy_text(...)` | Leer etiquetas y metadatos UTF-8 |
| `vmar_adtr_ffi_release(...)` | Liberar identificador opaco de 64 bits |
| `vmar_adtr_ffi_status_message(...)` | Consultar el detalle de un estado de error |

El identificador `uint64_t` **no es un puntero**. Cada análisis conserva
su propio informe, y el consumidor debe liberarlo. Para leer una cadena,
primero se consulta el tamaño necesario con destino `NULL` y capacidad 0;
luego se aporta el búfer. Un valor numérico `NAN` puede indicar que una
métrica no es calculable: primero se revisa el código de estado. Las claves
admitidas están descritas en
[`include/vmar_adtr/ffi.h`](../include/vmar_adtr/ffi.h).

## 6. Lugar de R en el ecosistema

`ADTR.DSNeuralRNAS/R` sigue siendo el **oráculo científico original e
independiente** de los hitos F2–F5. No hace falta moverlo a la carpeta C23.
RStudio y Rscript se utilizan para comprobar paridad, pero no son dependencias
del núcleo C23 ni del consumidor Python. Esta versión **no entrega un paquete
R nativo** para consumidores; esa interfaz puede abordarse de manera separada.

La API C23 de proyecciones `M(p)`, transformaciones `K(p)`, índices y redes
está en [`adtr.h`](../include/vmar_adtr/adtr.h), con ejemplo
`examples/c/01_referential_network.c`. La observación temporal directa
está en [`dynamics.h`](../include/vmar_adtr/dynamics.h), con ejemplo
`examples/c/02_dynamic_coupling.c`.
