# ADTR-F10 — Especificación consolidada (candidato)

**Principio rector.** ADTR identifica, observa, conserva, relaciona e interpreta conocimiento de sistemas heterogéneos respetando su naturaleza matemática, contexto y evidencia. No entrena, interviene ni infiere causalidad por sí mismo. F9-Final se congela como referencia; las fuentes, cabeceras y pruebas nativas anteriores permanecen intactas. La ampliación es aditiva. La versión nativa 0.3.0, SONAME 0 y ABI FFI 1.0 se conservan hasta la decisión de publicación F10-Final.

## Contratos científicos rectores

| Fase | Contrato / responsabilidad | Referencia normativa incluida |
|---|---|---|
| F2 | Identidad, proyecciones y métricas referenciales, perfil histórico | F2_CONTRACTS_AND_VALIDATION.md |
| F3 | Trayectorias dinámicas y acoplamiento interpretado | F3_CONTRACTS_AND_VALIDATION.md |
| F4 | Observación de aprendizaje y ABI FFI 1.0 | F4_CONTRACTS_AND_VALIDATION.md |
| F5 | Observación del aprendizaje decisional y objetivos Bellman | F5_RL_CONTRACTS_AND_VALIDATION.md |
| F6 | Madurez histórica y perfil científico `evidence_interval_v1` | F6_FINAL.md; F6_SCIENTIFIC_CONTRACT.md |
| F7 | `generalized_trajectory_v1`, `trajectory_archive_v1`, `traceability_interval_v1` | F7_CONTRACT.md; F7_FINAL.md |
| F8 | `relational_network_v1`, `network_bundle_v1`, `contextual_network_interval_v1` | F8_CONTRACT.md; F8_FINAL.md |
| F9 | `engine_observation_v1/v2`, perfiles de procedencia y conformidad | F9_CONTRACT.md; F9_FINAL.md |
| F10 | `scientific_consumer_v1`, lectura y evaluación pública | F10_USAGE.md |

Las referencias anteriores son parte integral de esta especificación: no se redefinen sus ecuaciones ni umbrales. Los contratos históricos y científicos de madurez no son intercambiables.

## Matemática común

Identidad de punto: (namespace, point_id); registro y ejecución tienen identidades propias. La precedencia es explícita y transitiva sobre un DAG, no inferida de la posición de una fila. En F9 v2 el namespace incorpora motor, revisión y huella. Las coordenadas pueden ser físicas, iteraciones, revisiones o etiquetas. No se impone pérdida o gradiente a un motor no neuronal.

Cada relación conserva tipo, extremos, dirección, criterio, contexto y evidencias. La lógica de cuatro estados sigma=S+2F distingue indeterminación, sustento, refutación y contradicción. Una coincidencia SHA-256 verifica bytes, no autenticidad ni suficiencia semántica. La densidad estructural y la sustentada son diferentes; la proyección excluye bucles y deduplica arcos. Para n puntos y arcos distintos a_lower y a_upper, CG=[a_lower/(n(n-1)),a_upper/(n(n-1))] cuando el denominador es aplicable. El extremo superior incluye relaciones no refutadas conforme al contrato F8; no anticipa relaciones aún no declaradas. DR y DF son coberturas de universos explícitos, no índices de entropía. T promedia los archivos incluidos según F8-Final.

I = alpha_T*T + alpha_DR*DR + alpha_DF*DF + alpha_CG*CG + alpha_ED*ED - alpha_RM*RM. Los pesos se normalizan entre dimensiones aplicables. El límite inferior utiliza mínimos de contribuciones positivas y máximo de RM; el superior invierte los extremos. La incertidumbre no se reemplaza por cero ni por un punto medio. No se penaliza automáticamente la contradicción. ED y RM se suministran explícitamente; el consumidor CLI mantiene ambas desconocidas. El cálculo nativo C23 admite dimensiones y pesos explícitos. No se introducen nuevos umbrales ni comparaciones de superioridad entre ámbitos heterogéneos.

## Banco integrado congelado

Cuatro archivos, 210 nodos seleccionados, 24 puntos, 198 relaciones sustentadas, 566 enlaces de evidencia, 23 arcos y cinco componentes débiles. T=DR=DF=1, CG=1/24, ED y RM desconocidos, pesos iguales exploratorios: I=[49/144,97/144]. Los 411 registros nuevos y los 43 de la captura MLP–ML específica pertenecen a cuatro archivos; no todos se proyectan como nodos. Las vinculaciones de evidencia no son experimentos independientes. Los contrastes históricos F2–F5 son repeticiones archivadas; la ejecución F9 utiliza motores originales y casos controlados. Los resultados RL y meta-control se conservan sin selección retrospectiva. Image no forma parte del banco: no se recuperó su distribución C23. No se anuncia integración visual nativa.

## Independencia y extensión

Los adaptadores consumen APIs de productores, declaran identidad, versión, huella, contexto, esquema, unidades y evidencia, y prueban conformidad con un protocolo explícito. `engine_observation_v2.h` permite nuevos productores sin modificar el núcleo. El perfil estricto no equivale a una versión compatible; un protocolo compatible tampoco certifica toda la semántica de un motor. No ejecutar fuentes de terceros no confiables sin aislamiento. Las interfaces F10 son consumidores del núcleo, no oráculos independientes. Los scripts R históricos siguen siendo referencias matemáticas independientes y no llaman al nuevo consumidor.
