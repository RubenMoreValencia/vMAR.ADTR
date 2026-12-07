# Manual de utilización ADTR-F10 Candidato

## Instalación y ejecución

Requisitos: CMake compatible con C_STANDARD 23 (se recomienda >=3.25), Clang con C23/C2x, Python >=3.10. En macOS seleccione explícitamente la versión mínima objetivo compatible con su entorno; por ejemplo 15.7 en el Mac validado anteriormente. No se declara compatibilidad con versiones de macOS no probadas.

```sh
cmake -S . -B build-f10 -DCMAKE_C_COMPILER=clang -DCMAKE_BUILD_TYPE=Release -DVMAR_ADTR_BUILD_SHARED=ON -DVMAR_ADTR_BUILD_TESTS=ON -DCMAKE_OSX_DEPLOYMENT_TARGET=15.7
cmake --build build-f10 -j 4
python3 scripts/validate_f10.py build-f10 mac-f10
cmake --install build-f10 --prefix "$HOME/.local/vmar-adtr-f10"
```
En Linux omita `CMAKE_OSX_DEPLOYMENT_TARGET`. El validador nuevo propaga la versión objetivo del cache de CMake a los consumidores Clang en macOS, sin editar los scripts históricos. Use una identidad nueva al repetir. Los seis controles de versiones pueden repetirse por separado con `python3 scripts/test_f9_version_modes.py build-f10 mac-f10-versions` (en macOS exporte el mismo MACOSX_DEPLOYMENT_TARGET antes). Los controles negativos producen errores deliberados. No cambie hashes para hacerlos pasar.

## C23 y CLI

`include/vmar_adtr/consumer.h` expone cinco nuevas funciones de lectura por ruta: abrir archivo F7 o contenedor F8, resumir trayectoria y trazabilidad, resumir red y evaluar madurez. Los objetos recuperados deben liberarse mediante la API histórica. Las funciones de resumen no cambian el resultado del llamador ante error. La apertura usa los importadores nativos que revalidan integridad y coherencia. No se modifican los archivos leídos. Los punteros de objetos nativos no se transportan entre lenguajes. La API C23 admite contexto, criterio, ED/RM, pesos y universos explícitos con los contratos originales.

`adtr_inspect` se instala en `bin/` y ofrece `profile`, `archive-summary PATH [RECOVERED]`, `archive-records PATH`, `network-summary PATH`, `network-records PATH`, `network-maturity PATH REFERENCES FUNCTIONS [RECOVERED]`. Los dos universos CLI son listas separadas por comas, no vacías, sin comas internas (hasta 256 etiquetas cada una); para etiquetas con comas o alcances adicionales use la API C23. El CLI usa todos los contextos/criterios de la red, pesos iguales, ED/RM desconocidos. Devuelve TSV, código distinto de cero en error. Los registros son exportaciones TSV heterogéneas de F7/F8, no tablas rectangulares. Las métricas no definidas pueden ser NaN. La ruta RECOVERED debe designar una recuperación que el investigador desea contrastar; pasar dos veces el mismo archivo solo demuestra lectura/reconstrucción repetida y no prueba recuperación independiente de un respaldo externo.

```sh
./build-f10/adtr_inspect archive-summary evidencia/F9_Final/extended/linux-final/equdif_rl.adtrar
./build-f10/adtr_inspect network-summary evidencia/F9_Final/extended/linux-final/ecosystem.adtrnw
```

## Python

Se conserva el binding ctypes histórico de ABI 1.0. El nuevo `ScientificConsumer` ejecuta el consumidor nativo por proceso separado, sin depender de la disposición de structs C ni de `ctypes` para las nuevas operaciones. No es una implementación Python de las ecuaciones. Instale la biblioteca CLI mediante CMake y el paquete Python mediante `python3 -m pip install ./python` (o utilice `PYTHONPATH=python/src`). Configure `VMAR_ADTR_INSPECT` con la ruta al ejecutable; para la API ctypes anterior configure `VMAR_ADTR_LIBRARY_PATH` con la biblioteca compartida.

```python
from vmar_adtr import ScientificConsumer
c = ScientificConsumer('build-f10/adtr_inspect')
p = 'evidencia/F9_Final/extended/linux-final/ecosystem.adtrnw'
print(c.network_summary(p))
refs = ['controlled','forced_rollout','meta_adaptive','xy_v1']
funcs = 'loss gradient_norm energy_proxy state q_scores action next_state reward theta meta_event eta_proposed eta_applied centroid calibration query decision'.split()
print(c.network_maturity(p, refs, funcs, recovered=p))
```

## R

Interfaz base R, sin paquete externo ni compilador R: `source("interfaces/R/adtr_scientific.R")`, `c <- adtr_consumer("build-f10/adtr_inspect")`. `c$network_summary(p)` devuelve un vector numérico nombrado. `c$archive_records(p)` y `c$network_records(p)` devuelven líneas TSV. `c$network_maturity(p,refs,funcs,recovered=p)` utiliza el cálculo C23. Ejecutar desde raíz:

```r
Sys.setenv(VMAR_ADTR_INSPECT=file.path(getwd(),"build-f10","adtr_inspect"))
source("reference/run_in_RStudio_F10_consumer.R",encoding="UTF-8")
Sys.setenv(VMAR_ADTR_F9_FINAL_RUN="mac-f10")
source("reference/run_in_RStudio_F9_Final.R",encoding="UTF-8")
```
La primera prueba es integración R–CLI–C23; la segunda es el oráculo independiente de F9, no sustituido por F10. R no estaba instalado en el entorno de construcción Linux; ambas ejecuciones locales quedan por verificar para el nuevo candidato.

## Sanitizadores y consumidores externos

```sh
cmake -S . -B build-f10-asan -DCMAKE_C_COMPILER=clang -DCMAKE_BUILD_TYPE=Debug -DCMAKE_OSX_DEPLOYMENT_TARGET=15.7 -DCMAKE_C_FLAGS='-fsanitize=address,undefined -fno-omit-frame-pointer' -DCMAKE_EXE_LINKER_FLAGS='-fsanitize=address,undefined' -DCMAKE_SHARED_LINKER_FLAGS='-fsanitize=address,undefined'
cmake --build build-f10-asan -j 4
ctest --test-dir build-f10-asan --output-on-failure
```
No use el build ASan con scripts históricos de consumidores externos sin añadir también flags de enlace de sanitizadores; las 24 pruebas nativas son la puerta ASan de este candidato. La ejecución fresca de motores se valida en Release. Ejemplo externo CMake en `examples/consumer_f10`, con `CMAKE_PREFIX_PATH` apuntando a la instalación. Linux: instalación y enlace estático/compartido probados. La auditoría de símbolos comprueba presencia de símbolos históricos, no certifica todas las ABI de otras plataformas; se conserva la cabecera FFI y se ejecutan pruebas históricas.

## Publicación y alcance

F10-Candidato sigue siendo 0.3.0/ABI 1.0. La versión 1.0.0 y GitHub requieren la decisión de F10-Final. No se publican binarios de terceros. Se preservan licencias MIT y fuentes auditadas. `vMAR.Image` permanece pendiente. La interfaz R es un script base R, no un paquete CRAN; la nueva interfaz Python/CLI no ofrece construcción de redes ni todos los controles nativos, solo lectura, exportación y evaluación de ámbito explícito. Construcción y evaluación avanzada permanecen disponibles en la API C23 original. No hay cambios en el formato de persistencia.
