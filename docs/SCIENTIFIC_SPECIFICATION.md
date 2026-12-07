# Scientific specification / Especificación científica — vMAR.ADTR 1.0.0

**Principio rector.** ADTR constituye una infraestructura científica para identificar, observar, conservar, relacionar e interpretar el conocimiento producido por sistemas heterogéneos, respetando sus fundamentos matemáticos, su evolución, su contexto y sus evidencias, sin sustituir sus mecanismos de producción de conocimiento.

Esta distribución consolida, no redefine, las especificaciones normativas F2–F10. El núcleo C23 es la implementación de referencia computacional; R y Python contienen oráculos independientes y consumidores diferenciados. Los contratos siguientes conservan su versión y sus límites de aplicabilidad.

| Fase | Contrato normativo incluido | Unidad de interpretación |
|---|---|---|
| F2 | [F2](F2_CONTRACTS_AND_VALIDATION.md), `legacy_r_0_1_0` | Proyecciones M(p), transformaciones K(p), red histórica |
| F3 | [F3](F3_CONTRACTS_AND_VALIDATION.md) | Incrementos de L, g, eta, acoplamiento interpretado |
| F4 | [F4](F4_CONTRACTS_AND_VALIDATION.md) | Estados confirmados, ABI FFI 1.0 |
| F5 | [F5](F5_RL_CONTRACTS_AND_VALIDATION.md) | Objetivos Bellman y trayectorias decisionales |
| F6 | [F6](F6_SCIENTIFIC_CONTRACT.md), [F6-Final](F6_FINAL.md) | Madurez histórica y `evidence_interval_v1` |
| F7 | [F7](F7_CONTRACT.md), [F7-Final](F7_FINAL.md) | Identidad, precedencia, persistencia, trazabilidad |
| F8 | [F8](F8_CONTRACT.md), [F8-Final](F8_FINAL.md) | Relación, evidencia, red contextual y contenedor |
| F9 | [F9](F9_CONTRACT.md), [F9-Final](F9_FINAL.md) | Procedencia de motores, observación v1/v2 y compatibilidad |
| F10 | [Síntesis F10](F10_SCIENCE.md), [consumo](F10_USAGE.md), [HF1](F10_HF1.md) | `scientific_consumer_v1` y autonomía de dependencias |

## Identidad y transformación

El dominio referencial histórico distingue filas de proyección y puntos. K(p) enumera pares ordenados distintos de las proyecciones de p; sus reglas históricas no se aplican automáticamente a las redes nuevas. La identidad persistente moderna es (namespace, point_id). En F9-v2 el namespace vincula motor, revisión y huella de fuentes. Cada observación tiene su identidad de registro, objeto, ejecución, contexto, representación, rol, función, naturaleza, esquema, coordenada, unidad y evidencia. Una coordenada temporal, una revisión y una categoría no son equivalentes. Un DAG de precedencia expresa únicamente el orden declarado: no se infiere causalidad ni se imputa un dato ausente.

## Dinámica, relación y evidencia

El perfil neuronal histórico utiliza ΔL=L_i−L_(i−1), Δg=g_i−g_(i−1), Δη=η_i−η_(i−1), I=L_(i−1)−L_i y P=η_(i−1)g_(i−1). Sus umbrales y casos no calculables están en F3; no se imponen a EQUDIF, Prototypes u otros motores. F8 permite relaciones tipadas explícitas con soporte/refutación independientes: estado σ=S+2F, con 0 indeterminado, 1 sustentado, 2 refutado y 3 conflicto. La elegibilidad exige evidencia con bytes verificados y polaridad declarada; SHA-256 no prueba autenticidad, verdad semántica o suficiencia científica. El grafo proyectado deduplica arcos entre puntos, excluye bucles y distingue estructura de sustentación. La densidad dirigida es a/[n(n−1)] cuando es aplicable; componentes son débiles. La conectividad superior permite relaciones declaradas no refutadas conforme a F8-Final, no relaciones inexistentes.

## Madurez e identificación

I = α_T T + α_DR DR + α_DF DF + α_CG CG + α_ED ED − α_RM RM. Se normalizan los pesos de las dimensiones aplicables. Las contribuciones positivas usan su extremo inferior/superior; RM se resta con extremo opuesto. Una dimensión desconocida no equivale a cero ni a un promedio. Los pesos iguales son exploratorios, no calibrados universalmente. Las coberturas DR/DF usan universos explícitos de contexto y función; no son entropías. T se deriva de los archivos F7 según F8-Final. Las condiciones de recuperación, contradicción y comparabilidad se mantienen en esos contratos. No se transfieren los umbrales históricos al intervalo científico.

En el ámbito integrado F9-Final: T=DR=DF=1, CG=23/(24×23)=1/24; ED y RM indeterminados. I=[49/144,97/144]=[0.3402777778,0.6736111111]. Los 210 nodos y 198 relaciones son una proyección seleccionada de cuatro archivos; no representan toda la producción de vMAR. Las dimensiones desconocidas requieren una definición operacional posterior, no una estimación arbitraria. Comparaciones entre ámbitos diferentes requieren controlar universo y ponderaciones.

## Scientific boundary / límite científico

ADTR is an observational infrastructure, not a learner, optimizer, causal inference engine or certificate of predictive superiority. Positive and negative results are preserved. Scientific evidence and executable contracts are not claims of universal validity. The original R source stays independent. The native image engine is not in the validated integration bank; future producers enter through the documented adapter contract. See [experimental evidence](EXPERIMENTAL_EVIDENCE.md) and [validation report](VALIDATION_REPORT.md).
