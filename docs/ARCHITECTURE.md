# Architecture / Arquitectura

```mermaid
flowchart TD
  A[Independent vMAR producers] --> B[Optional producer adapters F9]
  B --> C[engine_observation_v1/v2]
  C --> D[F7 trajectory and evidence archives]
  D --> E[F8 typed relational network and bundle]
  E --> F[F6 contextual maturity evaluation]
  D --> G[F10 scientific consumer]
  E --> G
  F --> G
  G --> H[C23 / CLI]
  H --> I[Python subprocess consumer]
  H --> J[Base R consumer]
  K[Historical F2–F5 core and FFI 1.0] --> H
  K --> L[Python ctypes]
  M[Independent R/Python mathematical references] -. contrast .-> D
  M -. contrast .-> F
```

- **Núcleo:** `src/` y `include/vmar_adtr/` implementan los contratos matemáticos. La biblioteca estática/compartida no enlaza motores externos. No se cambia el código científico en esta entrega.
- **Productores:** `adapters/f9/`, `adapters/f9_final/`, y `reproducibility/` son consumidores de APIs externas para experimentación; se incluyen 81 fuentes/cabeceras auditadas y licencias MIT. No son dependencias obligatorias del núcleo.
- **Persistencia:** formatos canónicos `trajectory_archive_v1` y `network_bundle_v1` preservados. La importación revalida bytes y coherencia. No hay garantía de inmutabilidad externa, firma ni cifrado.
- **Consumo:** `tools/adtr_inspect.c` usa funciones nativas de lectura; Python y R usan procesos separados. El FFI histórico usa handles opacos; se mantiene ABI 1.0. C23 expone funciones de construcción y evaluación más amplias que el CLI.
- **Validación:** `tests/`, `scripts/` y `reference/` contienen pruebas y oráculos. Los resultados archivados y nuevas ejecuciones tienen identidades diferenciadas. Los 89 símbolos anteriores a F10 y cinco funciones de consumo son preservados.

## Version identity

Release/product and Python source package: 1.0.0. Native CMake package/kernel: 0.3.0, shared library major/SONAME 0, FFI ABI 1.0. Esta separación preserva consumidores históricos que solicitan `find_package(vmar_adtr 0.3 CONFIG REQUIRED)` y el handshake FFI. Los formatos científicos tienen versiones propias.
