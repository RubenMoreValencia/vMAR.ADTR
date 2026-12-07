# ADTR-F6 — candidato integrado

Núcleo histórico 0.3.0, ABI FFI 1.0 sin cambios. API adicional C en `maturity.h`; no se ha cambiado la versión histórica ni publicado el candidato. La madurez mide integración e interpretación sustentadas en evidencia, no el volumen de relaciones.

## Perfil histórico

`vmar_adtr_maturity_compute` consume tablas explícitas; `vmar_adtr_maturity_from_model` deriva tablas del modelo nativo sin duplicar operaciones del núcleo. El resultado contiene 14 valores y condiciones en orden R/08, pesos normalizados, índice, categoría, cinco niveles independientes, decisión y banderas de interpretación. El criterio se calcula con el promedio sin redondear; el consumidor puede redondear a seis decimales para exhibición. Los pesos originales suman 1,08; índice = suma de pesos cumplidos / suma total. Umbrales 0,45, 0,65 y 0,85. Las banderas 1,2,4,8 indican, respectivamente, combinación factual/interna trazable, relación sistémico-funcional, ausencia de nivel 4 y ausencia de nivel 5. Los textos de justificación C son síntesis, no reproducción literal del reporte R. El perfil histórico reconoce palabras y etiquetas declaradas; no verifica causalidad ni dinámica por sí solo. Se exige entrada finita y consistente; se rechazan aristas huérfanas, duplicados de nodo, pesos negativos, no finitos o de suma cero. R admite algunos de estos casos; no se reclama equivalencia fuera del dominio válido estricto. Red vacía o sin aristas: rechazo, coherente con validadores originales. El reconocimiento textual ignora mayúsculas ASCII y latinas UTF-8; no implementa todas las reglas de localidad de R ni coincidencias de frases entre filas. Las filas deben identificar nodos existentes. La API no adquiere propiedad de las entradas; resultado de tamaño fijo con textos estáticos. No se incorpora FFI F6 todavía.

## Perfil ampliado

`vmar_adtr_evidence_evaluate` recibe seis dimensiones en orden T, DR, DF, CG, ED, RM. Cada valor confirmado o no cumplido debe estar en [0,1] y tener fuente, ruta, artefacto y justificación no vacíos. No aplicable exige justificación. Indeterminado no se agrega como fracaso; cobertura = (confirmados + no cumplidos)/(6 - no aplicables), NaN si ninguna dimensión aplica. La función verifica estructura de procedencia, no autenticidad del artefacto ni validez científica de la medición. No calcula un índice ampliado, porque no se han aprobado normalizaciones, pesos ni umbrales. La fórmula del libro permanece como horizonte y no se equipara con R/08.

## Ejecución

```sh
cmake -S . -B build-f6 -DCMAKE_BUILD_TYPE=Release -DVMAR_ADTR_BUILD_SHARED=ON
cmake --build build-f6 -j 4
ctest --test-dir build-f6 --output-on-failure
./build-f6/example_adtr_f6
./build-f6/test_maturity --csv > evidencia/F6/C23_maturity.csv
```

En RStudio, abrir la raíz y ejecutar `source('reference/run_in_RStudio_F6.R', encoding='UTF-8')`. El script usa copias intactas de R/01 y R/08 y compara 70 registros de cinco casos, con tolerancia absoluta 1e-10 y etiquetas exactas. No usa C para calcular expectativas. R no está instalado en el entorno de construcción; la ejecución queda pendiente. Se requiere ampliar el banco antes de cierre (umbrales, pesos personalizados, variantes de texto, errores y reportes literales). Para CLion abrir CMakeLists.txt y elegir Clang y Release o Debug. Los logs locales están en evidencia/F6. No se incluyen binarios dependientes de plataforma.
