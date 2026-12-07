# C23 API — referencia pública

Requisitos de construcción: Clang con C23/C2x, CMake >=3.25 recomendado. Linux/macOS son los entornos ensayados; no se afirma soporte binario universal. Configure un objetivo macOS explícito si aplica.

```sh
cmake -S . -B build-release -DCMAKE_C_COMPILER=clang -DCMAKE_BUILD_TYPE=Release
cmake --build build-release -j 4
cmake --install build-release --prefix "$HOME/.local/vmar-adtr"
cmake -S examples/consumer_f10 -B build-consumer -DCMAKE_C_COMPILER=clang -DCMAKE_PREFIX_PATH="$HOME/.local/vmar-adtr"
cmake --build build-consumer
./build-consumer/consumer_static evidencia/F9_Final/extended/linux-final/ecosystem.adtrnw
```

Añada `-DCMAKE_OSX_DEPLOYMENT_TARGET=15.7` y `export MACOSX_DEPLOYMENT_TARGET=15.7` en el Mac ya probado; elija explícitamente el objetivo que corresponda en otros entornos. `vmar_adtr::static` y `vmar_adtr::shared` son targets instalados. `find_package(vmar_adtr 0.3 CONFIG REQUIRED)` conserva su identidad nativa aunque la distribución sea 1.0.0.

| Cabecera | Contrato / responsabilidad |
|---|---|
| `adtr.h`, `dynamics.h` | Proyecciones, métricas, red histórica, dinámica observacional |
| `ffi.h` | ABI 1.0, handles opacos, consulta y liberación |
| `maturity.h`, `maturity_science.h` | Madurez histórica/científica |
| `trajectory.h`, `trajectory_archive.h` | Identidad, observaciones, evidencia y persistencia |
| `relational_network.h`, `network_science.h` | Relaciones tipadas, bundles, evaluación contextual |
| `engine_observation.h`, `engine_observation_v2.h` | Adaptación de productores |
| `consumer.h` | Cinco operaciones públicas de apertura/resumen/madurez por ruta |

Las firmas, tipos, ownership y códigos de estado normativos residen en las cabeceras y documentos F2–F10. No se exponen estructuras privadas mediante FFI. Los objetos nativos recuperados se liberan con la función de liberación de su contrato. No use vistas prestadas después de liberar el propietario; valide cada retorno. Los límites y NaN del contrato no se reemplazan por cero. Los archivos importados pueden ser no confiables: verifique origen y límites.

`adtr_inspect` (instalado en `bin`) ofrece `profile`, `archive-summary PATH [RECOVERED]`, `archive-records PATH`, `network-summary PATH`, `network-records PATH`, `network-maturity PATH REFERENCES FUNCTIONS [RECOVERED]`. Los universos CLI son listas separadas por comas. El CLI mantiene pesos iguales y ED/RM desconocidos; la API C23 admite filtros, pesos y dimensiones explícitos. El archivo `RECOVERED` debe representar la recuperación a contrastar. Leer el mismo archivo dos veces solo prueba reconstrucción repetida, no recuperación de un respaldo independiente.

Ver [F10_USAGE](F10_USAGE.md), [API original](API_USAGE.md) y [API original en español](API_USAGE.es.md). Ejemplos de instalación: `examples/consumer_cmake` (FFI histórica) y `examples/consumer_f10` (nueva API).
