# Python — instalación y utilización científica

Python >=3.10; el paquete fuente `vmar-adtr` 1.0.0 no incluye binarios nativos. Compile/instale primero ADTR según [API C23](API_C23.md). Use un entorno virtual para separar dependencias.

```sh
python3 -m venv .venv-adtr
source .venv-adtr/bin/activate
python -m pip install ./python
export VMAR_ADTR_INSPECT="$HOME/.local/vmar-adtr/bin/adtr_inspect"
export VMAR_ADTR_LIBRARY_PATH="$HOME/.local/vmar-adtr/lib/libvmar_adtr.dylib"
```

En Linux use `libvmar_adtr.so`; ajuste `lib/` si configuró un directorio de instalación distinto. `NativeLibrary` mantiene el handshake FFI 1.0, `Analysis`, `Sample`, `analyze`, `from_vmar_ml_trace` y `FrozenBellmanProbe` conservan su comportamiento histórico. Las integraciones de ML/RL son opcionales y requieren sus respectivos paquetes originales; no se instalan automáticamente. Las pruebas ausentes se omiten de forma explícita, no se consideran éxitos de integración.

```python
from vmar_adtr import ScientificConsumer
c = ScientificConsumer()
p = 'evidencia/F9_Final/extended/linux-final/ecosystem.adtrnw'
print(c.network_summary(p))
refs = ['controlled','forced_rollout','meta_adaptive','xy_v1']
funcs = 'loss gradient_norm energy_proxy state q_scores action next_state reward theta meta_event eta_proposed eta_applied centroid calibration query decision'.split()
print(c.network_maturity(p, refs, funcs, recovered=p))
```

El consumidor también ofrece `archive_summary`, `archive_records`, `network_records`. Los dos métodos `records` devuelven TSV heterogéneo, no una sola tabla rectangular. `recovered=p` prueba reconstrucción repetida; no demuestra restauración de respaldo independiente. `ScientificConsumer` ejecuta C23; no es el oráculo matemático. C23 ofrece controles avanzados no expuestos en Python/CLI.

Validación desde el repositorio: `python3 scripts/validate_f10_python.py build-release`. La puerta de distribución crea un wheel fuente puro en un directorio temporal, lo instala sin red en un entorno limpio y ejecuta pruebas sobre biblioteca/CLI instalados. Para construir el wheel offline se requiere `setuptools>=77` instalado en el intérprete de validación. No se ha publicado en PyPI.
