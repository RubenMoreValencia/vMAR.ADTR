# ADTR-F7 — Generalized evidence and trajectories / Evidencia y trayectorias generalizadas

**Candidate / candidato; 2026-12-06.** Base: exact F6 Final ZIP; no changes to historical source, headers or tests. CMake/Makefile extended. Kernel version macros and FFI ABI 1.0 remain unchanged; versioning decision deferred to publication. F6 macOS/RStudio approval supplied by researcher, not rerun here.

## Scientific contract / Contrato científico

The original ADTR book distinguishes persistent referential identity, contextual projections and transformations that need not be temporal (chapters 3–7). The approved roadmap F7 (section 8) generalizes these notions. The following is an additive proposed operational contract, not a claim of equivalence to R/09 or a substitute for the historical dynamics API.

A point has identity p=(namespace_id,point_id), compared byte-for-byte. A record q=(record_id,p,object_id,run_id,context,representation,role,function,nature,kind,coordinate,schema,unit,values,evidence). Distinct observations of p may change any contextual attribute, object or run; IDs do not imply equality of values. A ledger is a finite DAG (V,E), E consists solely of explicit predecessor links, directed predecessor→successor. An appended record may reference only existing records of the same point identity; this guarantees acyclicity by construction, allows branching, convergence and cross-run changes; not all records are comparable. Strict precedence a≺b iff a path of length ≥1 exists. No inferred causal, temporal, functional or dynamic coupling from this relation. Cross-point relations are reserved for F8.

Coordinates: time (finite double, caller supplies coordinate units/context), iteration and revision (exact nonnegative integers through 2^53−1), event/version/transformation (nonempty label). No comparison is inferred even for two time coordinates; explicit edges assert declared precedence, not proof of clock order. Numerical values are finite vectors, including scalar length one; observation requires ≥1 component with schema/unit, other kinds permit zero values. Schema and unit are declared strings, not validated ontologies or automatic conversions. State vector components are not compared across schemas. Non-numeric state is represented by metadata/label and artifact; no typed categorical payload beyond those fields yet. Numeric coordinate unit is not separately typed; applications must document it in provenance. No implicit loss, gradient or learning rate.

Evidence e=(source,route,artifact,justification,sha256). Four nonempty strings indicate structural completeness only. Optional expected digest is lowercase SHA-256 (64 hex characters), artifact identifier required. Integrity states: absent (no digest), declared (digest but no check), match (provided bytes hash equals digest), mismatch (not equal). Verification operates on byte buffer supplied by caller, not path lookup. It records the latest check, not an append-only history of checks. Match is not proof of scientific validity, origin, authorship, or authenticity; no signing, trust store, timestamps, content binding to vector, or automatic evidence collection. The digest is not a substitute for F6 dimension measurements. Historical maturity scores remain unchanged.

Summary: counts of records, roots (zero incoming edges), explicit edges, structurally complete provenance and each integrity state. No composite score. Empty ledger returns zero counts. No automatic aggregation of reference coverage or dynamics. Exports TSV with header profile, record rows (index, kind, coordinate kind, numeric coordinate, integrity, vector length, predecessor count, 18 strings in header struct order as listed below), value rows (index, component index, number), edge rows (parent ID, child ID). Order preserved; no escaping because ASCII controls including tabs/newlines prohibited. Text is copied as bytes; caller responsible for valid UTF-8. Numeric locale must be C. Snapshot is externally readable, not an import/reconstruction API; no guarantee of transactional file write. Caller owns FILE and checks close. Persist actual artifacts independently. Null optional strings normalized to empty. Exports numeric coordinate 0 for label types. Record string order: record_id,namespace_id,point_id,object_id,run_id,context,representation,role,function,nature,coordinate_label,schema,unit,source,route,artifact,justification,sha256. Indices and enums zero based as in header. See `evidencia/F7/trajectory.tsv`.

## API, ownership and boundaries

`include/vmar_adtr/trajectory.h`: opaque ledger create/release, append, count/get/find, precedes, summarize, sha256, verify, export. Append deep-copies all data; errors leave logical ledger intact. Borrowed get data remains valid until release; integrity snapshot may become stale. Duplicate record IDs rejected, missing predecessors rejected, duplicate predecessors rejected, cross-point predecessor rejected, invalid enum/control character/nonfinite vector rejected. No thread safety or concurrent mutation guarantee. Current search is linear and transitive query walks predecessor links; not a large-scale indexed graph. SHA-256 portable C implementation validated with known vectors and external Python hashlib, not a certified crypto module. Native C API only; no new FFI/ABI/Python or R bindings. R and Python references consume output, not replace the C algorithm.

## Validation / Validación

Fixture has 8 records, 6 edges, 3 roots, 7 structurally complete provenance records, 4 digest declarations, 1 match, 1 mismatch, 2 absent. Branch a→b and a→c converges at d, then d→e→f. g is another point; h is independent even though same point. All 64 ordered precedence queries and 8 counts compared with independent Python set traversal; R oracle uses adjacency matrix powers. SHA-256 compared against hashlib for 15 sizes including padding boundaries and one million bytes. Native tests include deep copy, non-reflexivity, rejection and empty ledger; both static/shared. No R runtime here. Linux: 12/12 Release, 12/12 ASan/UBSan, 1016/1016 archived F2–F5, F6 70 and 12 records byte-identical, Python historical 9 pass/2 skipped, installed static consumer pass. No re-training. See logs.

## Execution / Ejecución

```
cmake -S . -B build-f7 -DCMAKE_C_COMPILER=clang -DCMAKE_BUILD_TYPE=Release
cmake --build build-f7 -j 4
ctest --test-dir build-f7 --output-on-failure
./build-f7/example_adtr_f7
./build-f7/test_trajectory --csv > evidencia/F7/trajectory_local.csv
./build-f7/test_trajectory --tsv > evidencia/F7/trajectory_local.tsv
python3 scripts/check_f7_reference.py build-f7/test_trajectory build-f7/libvmar_adtr.dylib
```
Linux: substitute `.so`. RStudio from root: `source('reference/run_in_RStudio_F7.R',encoding='UTF-8')`. Expected 72 records. F6 oracle can be rerun without renaming build: see environment variables in historical scripts. F2/F3 use F7 comparator with F7 copies; F4/F5 same replay script and library path. Manifest F6 Final archived as history; verify F7 manifest before regenerating evidence. No GitHub changes.

## Remaining gates / Pendientes

macOS and independent R run, richer independent cases including scalar states and time coordinate semantics, rehydration/import with verified artifact access, immutable history of integrity checks, structured coordinate unit/schema validation, scalability and real engine evidence (F9). No automatic mapping to F6 indices, no cross-point relation classification (F8), no claim that SHA verifies authenticity. Candidate is an integrated F7 foundation, not definitive phase closure. These omissions are explicit for review; do not advance F8 until scope and acceptance are agreed.
