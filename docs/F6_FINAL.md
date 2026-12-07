# ADTR-F6-Final — contrato científico complementario (candidato)

Base: candidato F6, núcleo 0.3.0, ABI FFI 1.0. Sin cambios en las fuentes ni cabeceras previas. La API adicional `maturity_science.h` no altera `maturity.h`. No constituye una nueva versión publicada.

## Matemática y alcance

El libro ADTR, capítulo 12, propone T, DR, DF, CG, ED y RM con signo negativo para riesgo. Esta extensión propone `evidence_interval_v1`, distinta del perfil histórico y de `evidence_verified_v1` (validación estructural). Las seis entradas son magnitudes externas normalizadas a [0,1]; no se deducen de cantidad de aristas. El consumidor debe documentar universo, denominador y método de medición: T, fracción de evidencias con procedencia completa respecto a las requeridas; DR, cobertura de sistemas pertinentes; DF, cobertura de funciones pertinentes; CG, cobertura de relaciones pertinentes sustentadas (no densidad bruta); ED, proporción de contrastes dinámicos sustentados respecto a los requeridos; RM, fracción ponderada de riesgos metodológicos identificados respecto a los evaluados. Estas son propuestas de operacionalización, no reglas calibradas ni funciones implementadas para extraer los seis valores desde una red. Un denominador ausente debe justificarse como indeterminado o no aplicable, nunca convertirse automáticamente en cero. Los ejemplos emplean valores sintéticos controlados.

Para dimensiones aplicables A, alpha_i=w_i/sum_A(w), w_i>=0. Con evidencia observada, contribución s_i alpha_i x_i, signo s=-1 para RM y +1 para las restantes. Para desconocidos, contribución [0,alpha_i] si signo positivo y [-alpha_i,0] si riesgo. La suma de extremos produce [L,U], envolvente conservadora sobre el dominio rectangular [0,1] (no intervalo probabilístico). No se supone independencia estadística. Si todos los pesos positivos aplicables tienen observación, score=L=U; si no, NaN. Una dimensión desconocida de peso cero no impide identificar el índice pero reduce cobertura no ponderada. No aplicable se excluye con justificación y renormaliza. Comparaciones requieren mismo protocolo, pesos y conjunto aplicable; cambiar aplicabilidad puede cambiar denominador. Si ningún peso positivo aplica, error INSUFFICIENT; pesos negativos o no finitos, NUMERIC. Cobertura no ponderada = observados/aplicables; ponderada = suma de alpha observados. Valores confirmados y no cumplidos son mediciones observadas, no etiquetas que sustituyen la magnitud; un criterio incumplido puede tener valor no nulo. Riesgo más alto disminuye el índice. Rango bruto [-1,1]; no se trunca ni se reutilizan los umbrales 0.45/0.65/0.85 del histórico. Pesos iguales por defecto son elección exploratoria, no validación empírica. Autenticidad de fuente y contenido de artefactos no se verifica por el mero registro de cadenas.

## API

`vmar_adtr_science_compute(dimensions, weights, out)` consume seis dimensiones ordenadas T,DR,DF,CG,ED,RM; weights NULL implica 1 cada una. Usa el contrato existente `vmar_adtr_evidence_evaluate`. Devuelve pesos normalizados, contribuciones inferior y superior por dimensión, límites, score, cobertura, cantidad aplicable y observada e indicador identified. Entradas prestadas durante la llamada; sin asignación dinámica; resultado intacto en error. Sin FFI nueva: el consumidor Python histórico permanece sin cambios. CSV de ejemplo para consumo externo. Los contratos de identidad, autenticación y relaciones generalizadas quedan fuera de esta extensión.

## Validación y ejecución

```
cmake -S . -B build-f6 -DCMAKE_C_COMPILER=clang -DCMAKE_BUILD_TYPE=Release
cmake --build build-f6 -j 4
ctest --test-dir build-f6 --output-on-failure
./build-f6/test_maturity_science --csv
```

RStudio desde raíz: `source('reference/run_in_RStudio_F6_Final.R', encoding='UTF-8')`. Primero ejecuta R/08 original (70 registros), después referencia matemática independiente (12 escenarios). No se ha ejecutado R en Linux por falta de Rscript. No confundir oráculo propuesto con validación consumada.

Regresión local: `PYTHONPATH=python/src VMAR_ADTR_LIBRARY_PATH="$PWD/build-f6/libvmar_adtr.dylib" python3 scripts/replay_f4_f5.py` (Linux `.so`). F5: 12 campos de correlación vacíos se comparan estrictamente con NaN; otros campos vacíos siguen siendo error. F2/F3: ejecutar emit_adtr_f2 y emit_adtr_f3 y redirigir a evidencia/F6/C23_F2_reemitido.csv y C23_F3_reemitido.csv, respectivamente; ejecutar `python3 evidencia/F6/comparar_F2_F3.py`.

Linux: 10/10 Release y 10/10 Debug ASan/UBSan; 1016/1016 registros archivados F2-F5; 70 registros históricos idénticos al candidato previo; Python 9 PASS y 2 skips por motores opcionales. No se reentrenaron motores. Pendiente: oráculo R ampliado y macOS, ampliar casos históricos de fronteras y pesos, evaluación con evidencias reales, calibración si se requiere, inspección/reportes extensivos y documentación de mediciones. No se declara cierre científico ni publicación. La carpeta incluye evidencias de ejecución en evidencia/F6_Final.
