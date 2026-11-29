# ADTR-F2 — Port boundary, contracts, and evidence register

**Status:** F2 implementation candidate; local C23 Make tests PASS; independent macOS/RStudio gates pending. **Never report R–C23 PASS without executing the actual external R oracle.**

## 1. Scientific scope

The source of record is the ADTR book and original R modules from `ADTR.DSNeuralRNAS` version `0.1.0`. F2 covers the following independently checkable operations:

| R source | C23 implementation | Verified target in the oracle |
|---|---|---|
| `03_matrices_adtr.R`: `construir_matrices_desde_objeto_adtr` | Deep-owned typed projections | 14 rows, per-projection system/representation/role/function/nature/source/observation |
| `04_transformaciones_adtr.R`: `construir_matriz_transformaciones_adtr`, `clasificar_transformacion_adtr` | Directed K(p) pair enumeration and rule classification | All 38 fixture pair records, rule IDs and original justification text |
| `05_metricas_adtr.R`: referential, transformation and complexity indices | `point_metrics`, `transform_metrics`, `complexity` | All four points, historic weights and normalization |
| `06_conjuntos_adtr.R`: `calcular_metricas_por_punto_adtr`, `construir_relaciones_puntos_adtr` | First-appearance point indexing and shared-system/function rules | Four points and all directed pair classes |
| `07_redes_adtr.R`: nodes, edges, metrics | Weighted directed graph with node types and degree/weight centrality | Twelve edges and node-level metrics |

This is a **selected functional core**, not a claim to port all R exports. R/01 supplies input constraints; R/02 inspection helpers, R/08 maturity, R/09 dynamic coupling and R/10 report generation remain outside the F2 public API. Future adapters may consume richer evidence without changing F2's historical rules.

## 2. Contract guarantees

### Object lifecycle and memory

- `model_create`: allocate a new, initially empty object; output is published only on success.
- `model_append`: validate six mandatory nonempty strings; deep-copy all eight fields; on failure the prior object state remains unchanged. Empty source is allowed, counted as not traceable in the legacy index.
- `model_seal`: refuse empty objects, reject repeated sealing; no later append permitted.
- Accessors and computations require a sealed object. Returned strings are immutable borrowed views, valid until release.
- `model_release` accepts `NULL`; all allocated strings and rows are freed. Caller must not access borrowed views afterward.

### Mathematical invariants

1. M(P) retains the sequence of caller-provided projections; each `point` denotes a referential identity.
2. `K(p)` enumerates `n(n-1)` non-reflexive ordered **row** pairs for `n>=2`, even when two rows share a referential system. R `expand.grid(origen, destino)` order is preserved.
3. Classifications use R's original ordered decision table. For unknown system pairs, the outcome is `relacion_indeterminada`, not a fabricated relationship.
4. Referential metrics are distinct category counts and the proportion of nonempty sources; no cryptographic source validation is inferred.
5. Transformational indices are counts divided by the actual K(p) row count. The composite index uses six nonnegative weights, explicit sum normalization and either single-point or declared collection maxima.
6. Graph edges represent all ordered nonidentical **point** pairs; their class depends on shared systems and/or functions. Weights are 2 for systemic-functional, 1 for shared-system, 0.5 for other classes, matching the R source.
7. Graph centralities normalize by **maximum within the graph**, not `n-1`, as in the original R implementation.
8. No status or metric implies causality, policy benefit, functional intervention or dynamic stability.

### Explicit errors

`ERR_ARGUMENT`, `ERR_MEMORY`, `ERR_OVERFLOW`, `ERR_STATE`, `ERR_NOT_FOUND`, `ERR_INSUFFICIENT`, `ERR_NUMERIC`. Failed scalar and struct result operations must leave the output uncommitted where stated. A one-row point has no K(p); a one-node graph has no interpoint edges. Neither condition should be silently returned as a valid zero-emergence conclusion.

### ABI/API boundary

The public C header uses an opaque `vmar_adtr_model*` for ownership. The struct layout is private. The API identifies itself as `0.1.0`, while the **rule profile is a separate version** `legacy_r_0_1_0`. Public API/ABI stability beyond experimental major version 0 is not promised. Shared-library support is an install/build capability, not yet a complete cross-language FFI wrapper.

## 3. Traceable oracle schema

The CSV uses:

`section,point,origin,destination,metric,value,label`

- `M`: seven fields of every projection.
- `K`: type and justification for all ordered transformations.
- `M_metrics`: seven referential indicators for every point.
- `K_metrics`: class counts/rates and combined indices for every point.
- `I`: R's single-point contextual complexity index.
- `G_edge`: relation type and weight of each edge.
- `G_node`: type, degrees, weights and normalized centralities.
- `summary`: total projection, point and edge counts.

An R script sources the **original** functions from a directory chosen independently in RStudio; it reconstructs the historical demonstrator and produces its own reference rows. It does not call the C API or reuse translated algorithms. Comparison is by unique record keys; labels must be identical and numeric values within `1e-12 + 1e-10*max(abs(a),abs(b))`.

## 4. Practical gate and evidence

1. **Lion C/CLion:** run CMake Debug, compile, CTest static/shared, Make check and shared, emit CSV. Preserve logs `01`–`05`.
2. **RStudio R:** run `reference/run_in_RStudio_F2.R`, choose original `ADTR.DSNeuralRNAS/R/01_validacion_adtr.R` in its separate folder. Preserve original R output `05-referencia-r.csv`, PASS log `06` and session details `07`.
3. **Lion C:** CMake stage install and hash C outputs, source/header, scripts and original R modules, preserving logs `08`–`09`.
4. **Audit:** review all PASS/FAIL states and any discrepancy before claiming F2 closure. Hash presence alone does not demonstrate parity.

## 5. Deferred scopes and risks to track

- R/08 maturity includes text-pattern heuristics and choice of thresholds: full equivalence deferred, not silently approximated.
- R/09 Level 4/5 uses correlations, small-sample regression and heuristic labels; its scientific analysis belongs to F3.
- Generic inspection of arbitrary R object/list structures is not part of the low-level C API; explicit adapters must define source provenance.
- Algorithmic cost of this additive reference implementation is acceptable for the small F2 fixtures but some accessors use repeated scans. Before large-scale graph workloads, measure complexity without changing semantics.
- The R source archive's package DESCRIPTION contains placeholder metadata; this C project does not alter it.
- Toolchain caveat: CMake and Rscript are not available in the preparation environment. Thus current verification is local GCC/Make only, pending researcher Mac/RStudio parity evidence.
