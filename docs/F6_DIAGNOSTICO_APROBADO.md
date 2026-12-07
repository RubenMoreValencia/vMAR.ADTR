# vMAR.ADTR — ADTR-F6
## Diagnóstico científico-tecnológico y documento rector de formalización

**Proyecto:** Filosofía DSNeural Fase 4 – Implementaciones  
**Dirección científica:** Dr. Rubén Alexander More Valencia  
**Fecha de auditoría:** 6 de diciembre de 2026  
**Alcance:** ADTR-F6 exclusivamente. No se modificaron los archivos fuente de las bibliotecas auditadas.  
**Estado:** auditoría de línea base y formulación aprobable; **F6 aún no está implementada ni cerrada**.

---

## 1. Dictamen ejecutivo

**Es viable continuar y ampliar vMAR.ADTR sin reconstruirlo.** Se ha identificado una implementación C23 **0.3.0**, con interfaz FFI **ABI 1.0**, y un consumidor Python **0.3.0.dev2**. La fuente histórica científica continúa siendo ADTR.DSNeuralRNAS en R **0.1.0**. En el repositorio público de C23, la última confirmación consultada es **`139f1847b44452a3b9579908ada61c31a334db5e`**, del **29 de noviembre de 2026**. El repositorio R muestra **`1d23885c901e518034496edab70d216e3a264a48`**, del **22 de septiembre de 2026**. Estos son puntos de revisión, no declaraciones de una publicación F6.

La compilación desde el archivo proporcionado en Linux/Clang 17 aprobó **6/6 CTest**; el mismo conjunto aprobó **6/6 bajo AddressSanitizer y UndefinedBehaviorSanitizer**. El consumidor C externo enlazado contra la instalación staged funcionó. Python aprobó **9/11 pruebas**, con dos *skips* por motores opcionales `vmar_ml` y `vmar_mlp_rl` no instalados. La repetición del núcleo C23 contra referencias archivadas produjo **345/345 coincidencias F2**, **255/255 F3**, **104/104 F4** y **312/312 F5**. Se realizaron 1.016 cotejos sin discrepancias bajo sus contratos respectivos; **no se volvió a ejecutar R** porque R no está instalado en este entorno. En F4/F5 se comparó C23 actual con su salida nativa histórica sobre las trayectorias guardadas, no con una nueva ejecución independiente de R.

**Hallazgo prioritario:** la madurez ecosistémica está implementada en R/08, pero no existe una API pública equivalente integral en el núcleo C23 auditado. Además, el libro y la función original R/08 presentan **formalizaciones no idénticas**; estas diferencias deben preservarse y describirse, no corregirse de manera retrospectiva.

## 2. Evidencia efectiva y procedencia

| Fuente | Versión/estado confirmado | Evidencia revisada | Alcance |
|---|---|---|---|
| `4.A.ADTR_DSNeuralRNAS__1.pdf` | Libro académico, 195 páginas | Cap. 3–8, 12–15, especialmente páginas PDF 66, 76, 86–89, 124–129, 133–138 | Marco teórico y diferencias con ejecución |
| `ProyectosR_FilosfiaDSNeuralRNAS.zip` | Paquete R `0.1.0`; módulos R/01–R/10 | Funciones de indicadores, índice, interpretación, decisión, inspección y reportes | Origen funcional histórico |
| `vMAR_Proyecto.zip` | C23 `0.3.0`; Python `0.3.0.dev2` | CMake, `include/`, `src/`, `tests/`, `reference/`, Python, evidencias F2–F5 | Núcleo C y continuidad histórica |
| GitHub `RubenMoreValencia/vMAR.ADTR` | `main` `139f1847…` | Árbol y SHA Git de archivos fundamentales | Estado público consultado |
| GitHub `RubenMoreValencia/ADTR.DSNeuralRNAS` | `main` `1d23885…` | `DESCRIPTION`, R/08 | Estado público consultado |
| Libros DSNeuralRNAS, MLP y ML | Fuentes de contexto | Arquitecturas, estados y salidas de aprendizaje | Posicionamiento de adaptadores |
| Libro de imágenes y ecosistema semántico | Fuentes de contexto | Representación, decisión, trazabilidad | Ampliación futura; no modifica F6 |
| `vMAR.Prototypes.zip` | Fuente complementaria | Estructura e integración contextual | Dependencia opcional futura; no implementada en F6 |

De 15 archivos públicos esenciales comparados mediante hash de objeto Git, **13 coinciden exactamente** entre el ZIP C23 y GitHub: configuración CMake, tres cabeceras, seis módulos C, configuración y dos pruebas Python. `README.md` y `CHANGELOG.md` presentan diferencias. El módulo **R/08 coincide exactamente** con el repositorio R público (`d31dc7a20bdb09fe28311bb4d6930acef4a70436`). El `DESCRIPTION` del ZIP R no coincide con el publicado: la versión pública corrige la autoría, pero aún conserva textos de plantilla para descripción y licencia. Evitar atribuir a los ZIP una identidad completa de la última publicación sin estos controles.

### 2.1. Pruebas ejecutadas, distinción metodológica

| Experiencia | Procedimiento realmente ejecutado | Resultado | Interpretación |
|---|---|---|---|
| C23 Debug | CMake/Clang 17, estática y compartida | 6/6 CTest PASS | Correspondencia funcional interna de contratos existentes |
| Sanitizadores | ASan+UBSan, estática y compartida | 6/6 PASS | No se detectaron errores en la cobertura de estas pruebas; no prueba ausencia universal de fallos |
| Consumidor instalado | CMake `find_package` sobre árbol de instalación | PASS | Instalabilidad y vínculo externo básico |
| Python | `unittest discover` y `libvmar_adtr.so` compilada | 9 PASS, 2 SKIP | Contratos disponibles; integración opcional incompleta aquí |
| F2 | Nueva emisión C vs CSV R archivado; claves únicas | 345/345; 316 exactas y 29 numéricas dentro de tolerancia | Paridad histórica reproducida |
| F3 | Nueva emisión C vs CSV R archivado; claves únicas | 255/255; 187 exactas y 68 numéricas dentro de tolerancia | Paridad histórica reproducida |
| F4 | Nuevas lecturas C de 18 estados archivados | 104/104 exactas | Repetibilidad C sobre referencia nativa; oráculo R nuevo pendiente |
| F5 | Nuevas lecturas C de 150 estados archivados | 312/312 exactas | Repetibilidad C sobre referencia nativa; oráculo R nuevo pendiente |

Las evidencias históricas de F4/F5 conservan hashes SHA-256 concordantes para sus CSV principales. Los **1.016 registros** no son 1.016 experimentos independientes, sino salidas comparadas bajo las cuatro baterías de pruebas.

## 3. Matriz de correspondencia científica libro–R–C23

**Leyenda:** E = equivalencia funcional histórica comprobada en casos archivados; P = equivalencia parcial por diferencias semánticas, de escala o cobertura; N = función no identificada en la API C23 auditada; H = hipótesis/alcance teórico pendiente de contrato cuantitativo.

| N.º | Componente rector | Libro | Implementación R | C23 0.3.0 | Dictamen y decisión F6 |
|---:|---|---|---|---|---|
| 1 | Punto referencial e identidad | Cap. 3: identidad factual | R/02–03: punto y fuente | `model.c`, `adtr.h` | **E** en perfil legado; conservar identidad estable |
| 2 | Sistemas referenciales | Cap. 4: observación/aprendizaje/control/aprendido | Cadenas `S_obs`, `S_apr`, `S_ctrl`, `S_learned` | Proyecciones y comparación textual | **E** en categorías históricas; no imponer sistemas exclusivos |
| 3 | Proyección de punto | Cap. 6, ecuaciones 6.1–6.3 | Matriz tabular con 7 campos más punto | `vmar_adtr_projection` | **E/P**: estructura equivalente; el libro exige evidencia justificada más amplia |
| 4 | Matriz multirreferencial `M(p)` | Conjunto ordenado de lecturas admisibles | R/03, conjunto de filas | `model.c` + getters | **E** para filas, tipos y orden del fixture |
| 5 | Transformaciones dirigidas `K(p)` | Cap. 7, pares `i ≠ j` | R/04; pares ordenados y clases | `transformations.c` | **E**: `n(n−1)` pares por filas, incluso mismo sistema |
| 6 | Clases y relaciones | Distinción estructural/funcional/dinámica | R/04, R/07, R/09 | `transformations.c`, `graph.c`, `dynamics.c` | **E/P**: preservar nombres y la distinción de inferencias |
| 7 | Métricas referenciales | Cap. 8: proporciones de cobertura/diversidad | R/05: recuentos únicos de sistemas, roles, etc. | `metrics.c`: recuentos | **P**: valores históricos no son las proporciones del libro; mantener ambos conceptos |
| 8 | Índice de complejidad | Cap. 8, ecuaciones 8.11–8.12 | R/05: seis pesos y normalización contextual | `vmar_adtr_complexity_compute` | **E/P**: el motor reproduce la definición R sobre datos controlados; denominadores del libro deben distinguirse |
| 9 | Conjuntos y métricas por punto | Cap. 9–10 | R/06: agrupaciones y puntos críticos | Acceso a puntos y métricas; sin todos los reportes | **P**; alcance de inspección pendiente |
| 10 | Red transformacional `G_ADTR` | Cap. 11: grafo dirigido ponderado | R/07: nodos/aristas/centralidad | `graph.c` | **E** en banco F2; centralidad normalizada por máximo de la red |
| 11 | Madurez ecosistémica | Cap. 12: síntesis y penalización de riesgo | R/08: 14 indicadores, índice, escala y decisión | Sin módulo integral público | **N/P**; prioridad F6 |
| 12 | Dinámica y acoplamiento | Caps. 13–14 | R/09: variaciones, coordinación y regresión | `dynamics.c` y FFI | **E** en bancos F3–F5; no equivale a causalidad |
| 13 | Niveles de evidencia relacional | Niveles 1–5 | R/08–09: relaciones y actualizaciones | F2 estructura y F3 niveles 4–5 | **P**; requiere procedencia por nivel |
| 14 | Trazabilidad, inspección y reportes | Caps. 8, 15: fuente, ruta, evidencia y justificación | R/02, R/05, R/10 | Solo fuente en índice legado; FFI provee contexto textual | **P/N**; ampliar perfil verificable sin cambiar índice legado |

**Regla:** una equivalencia E en el banco histórico es una constatación de ejecución, no una prueba de equivalencia formal universal en todos los datos admisibles.

## 4. Brechas confirmadas y su interpretación

### 4.1. Trazabilidad: dos nociones distintas

En el libro, cap. 8, pág. PDF 87, la ecuación (8.5) formula **cuatro elementos**: fuente identificada, ruta funcional, evidencia exportada y justificación interpretativa, con un valor ideal `T(p)=(a_p+b_p+c_p+d_p)/4`. En R/05 y C23, el índice histórico es la **proporción de filas con `fuente_programatica` no vacía**. R y C coinciden para esa medida, pero no calculan el índice de cuatro evidencias. **F6 no debe renombrar el índice histórico como si verificara rutas y archivos.**

### 4.2. Cobertura y diversidad: cantidades frente a proporciones

Las ecuaciones (8.1)–(8.4) del libro proponen ratios: `|S_p|/|S|`, `|R_p|/n_p`, `|P_p|/n_p` y `|F_p|/n_p`. R/05 y C23 devuelven principalmente **números de categorías distintas**. El cálculo de complejidad histórico normaliza por máximos del caso/colectivo; es otra operación. Se deberán publicar etiquetas separadas para `coverage_count` y `coverage_ratio`, además de denominadores explícitos, no sustituir las cifras históricas.

### 4.3. Madurez: modelo teórico frente a operación histórica

El libro, cap. 12, pág. PDF 126, plantea:

`M_eco(P,G_ADTR) = f(T, D_R, D_F, C_G, E_D, L_M)`

`I_eco = w1*T + w2*D_R + w3*D_F + w4*C_G + w5*E_D − w6*R_M`

`R_M` es el riesgo de sobreinterpretación; `L_M` es el límite metodológico declarado. El libro **no fija ahí una operacionalización única y completa de los seis componentes, pesos ni umbrales**.

R/08 define en cambio **14 condiciones** lógicas. Su índice histórico es:

`I_legacy = sum(w[j] * cumple[j]) / sum(w[j]),  j=1..14`.

Los pesos por defecto tienen suma **1,08**, normalizada internamente. No constituye un error de ejecución: la normalización es parte del contrato R. Los umbrales históricos son: `<0,45` sin madurez suficiente, `0,45–<0,65` inicial, `0,65–<0,85` intermedia, `>=0,85` alta. No hay un término `−w6*R_M` cuantificado. Por tanto, **la equivalencia de ambos índices es inexistente como igualdad algebraica**; se relacionan únicamente como dos operacionalizaciones vinculadas a la misma finalidad exploratoria.

### 4.4. Evidencia dinámica no se deduce de palabras

R/08 detecta presencia de componentes dinámicos y control con expresiones regulares en nombres/descripciones del conjunto ADTR (`loss`, `grad`, `eta`, `aprendizaje`, `control`, etc.). Esta condición es una **heurística declarativa**, no una prueba de coordinación temporal ni de dependencia funcional. El perfil legado debe reproducirse exactamente; cualquier nivel dinámico ampliado debe requerir trayectorias, medidas, contexto y procedencia verificables.

### 4.5. Validación, ausencias y seguridad interpretativa

`analizar_madurez_ecosistemica_adtr()` utiliza los validadores individuales de nodos/aristas, pero **no invoca `validar_red_adtr()`** dentro del flujo compuesto. En consecuencia, la pertenencia de cada extremo a la colección de nodos no queda garantizada por este punto de entrada. Los pesos personalizados tampoco se someten en R/08 a las validaciones de no negatividad y suma positiva que sí aparecen en R/05 para complejidad. Las ausencias/NA deben tratarse explícitamente, sin transformar evidencia desconocida en éxito o fracaso automático. Estos son controles prioritarios del perfil estricto F6; no justifican modificar retroactivamente los resultados válidos F2–F5.

### 4.6. Inspección y reportes

`R/02_inspeccion_puntos_adtr.R` contiene inspección de objetos, clasificación preliminar y selección de puntos; `R/10_reportes_adtr.R` exporta tablas, índices de archivos y reportes. El núcleo C23 prioriza puntos que entrega un consumidor por contrato. F6 debe aclarar qué operaciones se incorporan como **inspección estructurada del núcleo** y cuáles permanecen en consumidores sin reproducir estructuras arbitrarias de objetos R dentro de C.

## 5. Contrato matemático rector F6 — propuesta

### 5.1. Dos perfiles que nunca se confunden

**Perfil L: `legacy_r_0_1_0`.** Mantener denominadores, reglas de transformación, índices, categorías, convenciones de etiquetas y advertencias del comportamiento históricamente validado. Aceptar casos de entrada válidos del R/08 original y reproducir las seis funciones en C23 con salidas comparables. Publicar su origen y parámetros.

**Perfil V: `evidence_verified_v1` (nombre de trabajo).** Definir objetos de evidencia explícita para trazabilidad, diversidad, red, dinámica y riesgo. La ausencia de un dato necesario produce **`indeterminado` con motivo**, no un valor artificial. Este perfil será una extensión documentada y no puede reclamar equivalencia numérica con el perfil L ni con la ecuación general del libro hasta especificar la función completa y validar sus propiedades. No fijar aún pesos ni umbrales V como si fueran fórmulas originales.

### 5.2. Entrada y salida

**Entrada mínima histórica:** colección de puntos/proyecciones `M(P)`, nodos, aristas, sus tipos y justificaciones, pesos opcionales; identificadores que conserven su identidad referencial.

**Salida histórica:** tabla de indicadores con valor/criterio/cumplimiento, índice [0,1], clase, niveles 1–5 disponibles, interpretación y decisión funcional; acompañado del perfil y versión de reglas.

**Entrada ampliada:** identificadores de punto, ejecución y contexto; procedencia de fuente, ruta, artefacto y justificación; evidencia específica de relaciones; definiciones/denominadores de métricas; contexto de modelo o motor como dato, no dependencia enlazada.

**Salida ampliada:** calificación por dimensión con valor, evidencia, método, estado (`confirmado`, `no_cumple`, `indeterminado`, `no_aplica`), justificación, límites y hash/URI del artefacto cuando exista; agregación únicamente para dimensiones evaluables según contrato expresamente elegido.

### 5.3. Indicadores históricos de R/08

| N.º | Indicador | Peso bruto R | Condición |
|---:|---|---:|---|
| 1 | Multiplicidad de puntos | 0,08 | `n_puntos >= 3` |
| 2 | Trazabilidad promedio | 0,12 | promedio `>= 0,90` |
| 3 | Diversidad de tipos de punto | 0,08 | tipos `>= 2` |
| 4 | Punto factual observado | 0,08 | existe |
| 5 | Señales internas transformacionales | 0,08 | existen |
| 6 | Sistema de observación | 0,06 | `S_obs` presente |
| 7 | Sistema de aprendizaje | 0,08 | `S_apr` presente |
| 8 | Sistema de control | 0,08 | `S_ctrl` presente |
| 9 | Sistema aprendido | 0,08 | `S_learned` presente |
| 10 | Relaciones entre puntos | 0,06 | `n_aristas > 0` |
| 11 | Relaciones sistémico-funcionales | 0,06 | clase de arista presente |
| 12 | Componentes dinámicos | 0,08 | heurística textual original |
| 13 | Control | 0,08 | heurística textual original |
| 14 | Evidencia aprendida | 0,06 | heurística textual original |
| | **Suma** | **1,08** | división por suma en el cálculo |

**Clases históricas:** `red_transformacional_sin_madurez_ecosistemica_suficiente`, `base_ecosistemica_inicial`, `base_ecosistemica_intermedia`, `base_ecosistemica_alta`. Los cinco niveles relacionales deben permanecer separados del índice numérico: nivel 1 coexistencia, 2 sistema, 3 función, 4 coordinación dinámica, 5 acoplamiento interpretado. Ningún nivel prueba causalidad.

### 5.4. Propiedades obligatorias

- **Acotación:** con indicadores binarios válidos y pesos finitos no negativos de suma positiva, `0 <= I_legacy <= 1`.
- **Monotonía parcial:** con pesos no negativos, pasar un indicador de falso a verdadero sin alterar los restantes no reduce el índice histórico.
- **Invariancia por reordenamiento:** las filas de indicadores no alteran el índice si la clave y ponderación son únicas.
- **Invariancia por escala de pesos:** multiplicar todos los pesos válidos por una constante positiva no cambia el índice.
- **Ceros/ausencias:** denominadores cero, referencias inexistentes, conjuntos sin base y evidencia ausente tienen un estado o error explícito; no se convierten en afirmaciones sobre el sistema real.
- **Identidad:** cambiar sistema, representación, función o rol no transforma por sí mismo la identidad del punto; las relaciones dirigidas conservan origen/destino.
- **No causalidad:** acoplamiento, correlación, conectividad y centralidad no son estimadores causales por definición.
- **No duplicación:** F6 no implementa aprendizaje, ajuste de parámetros, inferencia visual ni control de otros motores.

## 6. Diseño técnico F6 — implementación integrada propuesta

### 6.1. Estructura de archivos prevista (NO creada dentro del código original)

```text
vMAR.ADTR/
  include/vmar_adtr/maturity.h       # nuevo contrato público C23 del perfil histórico
  src/maturity.c                     # cómputo histórico de R/08
  include/vmar_adtr/evidence.h       # tipos mínimos extensibles, sin motor externo
  src/evidence.c                     # validación y procedencia, alcance F6 acotado
  tests/test_maturity.c              # 14 indicadores, pesos, umbrales, casos límite
  tests/emit_adtr_f6.c               # salida comparativa del núcleo C23
  reference/oracle_adtr_f6.R         # referencia genuinamente independiente, usa R/01–R/10
  reference/run_in_RStudio_F6.R      # ejecución y exportación en Mac/RStudio
  docs/F6_SCIENTIFIC_CONTRACT.md     # perfiles, fórmula, condiciones y diferencias
  docs/F6_PARITY_AND_RELEASE.md      # matriz, paridad, alcance y aceptación
```

La FFI existente debe permanecer **ABI 1.0 sin ruptura** durante el primer traslado funcional C23. Si se decide exponer métodos F6 por FFI, se estudiará la compatibilidad semántica y la actualización de *feature bits*, versión y consumidores antes de cambiar el contrato público. La ampliación de reportes deberá ser estructurada y basada en datos públicos; no debe crear una dependencia circular con `vMAR.ML`, `vMAR.MLP.RL` ni otros motores.

### 6.2. Desarrollo en tres entregables significativos

**F6-A — línea base e invariantes:** congelar SHA de repositorios y evidencia, reproducir F2–F5, aprobar matrices de correspondencia, publicar semánticas distintas para recuentos y proporciones, y definir los casos de referencia.

**F6-B — madurez histórica C23:** incorporar las seis funciones equivalentes a R/08 bajo el perfil L, con pruebas para 14 indicadores, ponderaciones, niveles, decisiones y condiciones de entrada. No cambiar funciones existentes.

**F6-C — auditoría y salida reproducible:** inspección estructurada, reporte JSON/CSV opcional consumible, evidencia de procedencia, documentación y regresión completa. El perfil ampliado V puede registrar evidencia y estado indeterminado, pero su **índice numérico nuevo** requiere un subcontrato separado y no se declara validado por herencia de la fórmula R.

## 7. Plan experimental de aceptación F6

1. **Reproducibilidad C23:** Debug y Release; bibliotecas estática y compartida; Clang/GCC; sanitizadores; instalación y consumidor externo PASS.
2. **Preservación de F2–F5:** pruebas CTest, Python e integraciones opcionales (sin skips en el Mac configurado), bancos R–C23 y hashing de fuentes relevantes.
3. **Oráculo R/08 independiente:** cargar las funciones originales en R sin utilizar resultados C23 para generar la expectativa; comparar tabla de 14 indicadores, índice, clase, cinco niveles, interpretación y decisión.
4. **Casos límite:** 1/2/3 puntos, 0/1 relaciones (según validador), peso cero/negativo/NA/no finito, indicador repetido o faltante, nombres referenciales desconocidos, nodos/aristas inconsistentes y texto sugestivo sin evidencia dinámica.
5. **Fronteras de clasificación:** valores próximos y exactamente iguales a 0,45, 0,65, 0,85, bajo indicadores y pesos controlados.
6. **Conjunto analítico:** al menos un caso computable manualmente con resultado obtenido por ambos motores y una prueba de la expresión teórica que indique expresamente qué componentes aún no se pueden identificar.
7. **Salida científica:** junto a cada resultado debe figurar versión de reglas, perfil, origen, tipo de evidencia, denominadores, tolerancia numérica y advertencia interpretativa.
8. **Portabilidad:** Linux + macOS, RStudio en macOS, Python de consumo, prueba de distribución CMake; ausencia de dependencias de motores externos en la biblioteca base.
9. **Integridad:** manifiesto SHA-256, resultados exportados, comandos ejecutados, información de compilador y reporte de desvíos.

**Criterio de cierre:** F6 solo se aprueba cuando se haya implementado y contrastado el núcleo de madurez histórico, aprobado el oráculo R independiente, preservado F2–F5, validado el consumidor y documentado matemáticamente toda extensión. **Los resultados actuales respaldan el inicio de F6, pero no su cierre.**

## 8. Riesgos y decisiones científicas

| Prioridad | Riesgo/hallazgo | Decisión recomendada |
|---|---|---|
| Alta | Equiparar la ecuación del libro con la suma binaria R | Mantener dos perfiles explícitos; prohibir sustituir uno por otro |
| Alta | Inferir dinámica/coupling solo de palabras | Separar `presencia_declarada` de `evidencia_dinamica_confirmada` |
| Alta | Confundir índice de fuente con trazabilidad verificable | Publicar nombre, alcance, denominador y soporte por perfil |
| Alta | Saltar validador de red o pesos incorrectos | Validaciones estrictas y casos negativos sin modificar los resultados válidos anteriores |
| Media | Interpretar cobertura por cantidad como ratio | Salidas diferenciadas, con cardinalidades y denominadores |
| Media | 2 pruebas Python opcionales omitidas | Repetir en instalación con motores auténticos antes del cierre |
| Media | README/CHANGELOG ZIP distintos de GitHub | Utilizar `main` confirmado como documentación pública del punto de partida |
| Media | Metadata R original incompleta | Regularización editorial posterior, sin contaminar cambios F6 C23 |
| Media | Cambios no auditados de ABI | Mantener ABI 1.0; ampliar por evolución compatible documentada |

## 9. Comandos para reproducir la comprobación basal

En Linux con el proyecto `vMAR.ADTR` extraído, con compilador que soporte C23:

```bash
cmake -S . -B build-audit -DCMAKE_BUILD_TYPE=Debug \
  -DVMAR_ADTR_BUILD_SHARED=ON -DVMAR_ADTR_BUILD_TESTS=ON
cmake --build build-audit -j 4
ctest --test-dir build-audit --output-on-failure
./build-audit/emit_adtr_f2 > adtr_f2_c.csv
./build-audit/emit_adtr_f3 > adtr_f3_c.csv
cmake --install build-audit --prefix "$PWD/stage-audit"
cmake -S examples/consumer_cmake -B build-consumer \
  -DCMAKE_PREFIX_PATH="$PWD/stage-audit"
cmake --build build-consumer
./build-consumer/adtr_external_consumer
```

En macOS, usar la `.dylib` generada y RStudio para relanzar los oráculos existentes. Los archivos `reference/run_in_RStudio_F2.R` a `F5.R` deben ejecutarse con la biblioteca R original accesible y con los motores opcionales auténticos para F4/F5. No se han creado ni usado sustitutos R/Python de los cálculos del núcleo C23.

## 10. Dictamen final

ADTR-F6 es **científicamente pertinente y tecnológicamente ejecutable** como continuación de `vMAR.ADTR 0.3.0`. La decisión principal no es ampliar indiscriminadamente indicadores: es **incorporar de manera fiel R/08, conservar F2–F5, hacer explícitos los límites del indicador de madurez y preparar trazabilidad verificable sin modificar la semántica histórica**.

**Estado recomendado:** `ADTR-F6 / DIAGNÓSTICO REVISADO / IMPLEMENTACIÓN NO INICIADA`.

---

### Fuentes principales citables

- More Valencia, R. A. (2026). *Aprendizaje Dinámico Transformacional-Referencial ADTR.DSNeuralRNAS* (libro de trabajo; capítulos 3–8 y 12–15). Archivo suministrado `4.A.ADTR_DSNeuralRNAS__1.pdf`.
- Biblioteca original `ADTR.DSNeuralRNAS`, `R/01`–`R/10`, archivo ZIP y repositorio oficial: https://github.com/RubenMoreValencia/ADTR.DSNeuralRNAS
- Biblioteca nativa C23 `vMAR.ADTR`, API, ABI, Python y documentación F2–F5, ZIP y repositorio: https://github.com/RubenMoreValencia/vMAR.ADTR
- Archivos de la auditoría F6: salida CSV C23 F2–F3, reporte de repetición F4–F5, logs de compilación/pruebas, manifiesto de integridad.
