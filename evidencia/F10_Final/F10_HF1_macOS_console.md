```
[100%] Linking C executable test_engine_v2_shared
[100%] Built target emit_adtr_f2
[100%] Built target test_engine_v2_shared
rubenmorevalencia@MacBook-Pro-de-Ruben vMAR.ADTR % python3 scripts/validate_f10.py \
  build-f10 mac-f10
macOS deployment target: 15.7
Internal ctest changing into directory: /Users/rubenmorevalencia/Desktop/vMAR_Proyecto/vMAR.ADTR/build-f10
Test project /Users/rubenmorevalencia/Desktop/vMAR_Proyecto/vMAR.ADTR/build-f10
      Start  1: adtr_f2_contracts
 1/24 Test  #1: adtr_f2_contracts ................   Passed    0.43 sec
      Start  2: adtr_f3_dynamics
 2/24 Test  #2: adtr_f3_dynamics .................   Passed    0.26 sec
      Start  3: adtr_f4_ffi
 3/24 Test  #3: adtr_f4_ffi ......................   Passed    0.27 sec
      Start  4: adtr_f2_shared
 4/24 Test  #4: adtr_f2_shared ...................   Passed    0.55 sec
      Start  5: adtr_f3_shared
 5/24 Test  #5: adtr_f3_shared ...................   Passed    0.31 sec
      Start  6: adtr_f4_ffi_shared
 6/24 Test  #6: adtr_f4_ffi_shared ...............   Passed    0.32 sec
      Start  7: adtr_f6_maturity
 7/24 Test  #7: adtr_f6_maturity .................   Passed    0.29 sec
      Start  8: adtr_f6_maturity_shared
 8/24 Test  #8: adtr_f6_maturity_shared ..........   Passed    0.30 sec
      Start  9: adtr_f6_science
 9/24 Test  #9: adtr_f6_science ..................   Passed    0.29 sec
      Start 10: adtr_f6_science_shared
10/24 Test #10: adtr_f6_science_shared ...........   Passed    0.38 sec
      Start 11: adtr_f7_trajectory
11/24 Test #11: adtr_f7_trajectory ...............   Passed    0.31 sec
      Start 12: adtr_f7_trajectory_shared
12/24 Test #12: adtr_f7_trajectory_shared ........   Passed    0.31 sec
      Start 13: adtr_f7_archive
13/24 Test #13: adtr_f7_archive ..................   Passed    0.31 sec
      Start 14: adtr_f7_archive_shared
14/24 Test #14: adtr_f7_archive_shared ...........   Passed    0.32 sec
      Start 15: adtr_f8_network
15/24 Test #15: adtr_f8_network ..................   Passed    0.33 sec
      Start 16: adtr_f8_network_shared
16/24 Test #16: adtr_f8_network_shared ...........   Passed    0.33 sec
      Start 17: adtr_f8_final
17/24 Test #17: adtr_f8_final ....................   Passed    0.52 sec
      Start 18: adtr_f8_final_shared
18/24 Test #18: adtr_f8_final_shared .............   Passed    0.51 sec
      Start 19: adtr_f9_observation_static
19/24 Test #19: adtr_f9_observation_static .......   Passed    0.29 sec
      Start 20: adtr_f9_observation_shared
20/24 Test #20: adtr_f9_observation_shared .......   Passed    0.31 sec
      Start 21: adtr_f9_final_static
21/24 Test #21: adtr_f9_final_static .............   Passed    0.33 sec
      Start 22: adtr_f9_final_shared
22/24 Test #22: adtr_f9_final_shared .............   Passed    0.31 sec
      Start 23: adtr_f10_consumer_static
23/24 Test #23: adtr_f10_consumer_static .........   Passed    0.41 sec
      Start 24: adtr_f10_consumer_shared
24/24 Test #24: adtr_f10_consumer_shared .........   Passed    0.41 sec

100% tests passed, 0 tests failed out of 24

Total Test time (real) =   8.40 sec
F2: 345/345 coincide (referencia R archivada)
F3: 255/255 coincide (referencia R archivada)
F4: 104/104 archived records agree
F5: 312/312 archived records agree
historical.csv: 70/70 archived rows agree
science.csv: 12/12 archived rows agree
trajectory.csv: 72/72 archived rows agree
F7 independent Python graph reference: 72/72 PASS
F7 SHA-256 vs hashlib: 15/15 PASS
F7-Final trace/maturity independent Python: 152/152 PASS (8 scenarios)
F7-Final canonical binary: complete byte-for-byte PASS
F7-Final malformed/corrupt archive rejection: 10/10 PASS
ADTR-F7-Final native regression and independent Python gates PASS
ADTR-F8 independent Python: 5 scenarios, 110 fields PASS
ADTR-F8 regression and independent Python gates PASS
ADTR-F8-Final independent Python: 9 scenarios, 162 fields PASS
ADTR-F8-Final bundle independent SHA/framing PASS; malformed rejection 9/9 PASS
ADTR-F8-Final regression and independent Python gates PASS
F9 native capture: 88 samples T=[1.000000,1.000000]
F9 native capture: 43 samples T=[1.000000,1.000000]
F9 MLP-ML functional network: nodes=33 points=3 supported=22 arcs=2
F9 MLP-ML scoped maturity: [0.388889,0.722222], ED/RM unknown
F9 independent recovery: 88/88 observations, 73 explicit edges, exact SHA-256 PASS
F9 independent analytic/algebraic checks: 66/66 PASS; MLP training decrease observed (not independent optimizer parity)
F9 independent intermotor network: 22/22 relations, 66/66 evidence bindings, bundle SHA PASS
F9 scoped F6-F7-F8 maturity: independent interval PASS
ADTR-F9 archived native producer replay and F2-F8 regression PASS
F9 native capture: 88 samples T=[1.000000,1.000000]
F9 native capture: 43 samples T=[1.000000,1.000000]
F9 MLP-ML functional network: nodes=33 points=3 supported=22 arcs=2
F9 MLP-ML scoped maturity: [0.388889,0.722222], ED/RM unknown
F9 independent recovery: 88/88 observations, 73 explicit edges, exact SHA-256 PASS
F9 independent analytic/algebraic checks: 66/66 PASS; MLP training decrease observed (not independent optimizer parity)
F9 independent intermotor network: 22/22 relations, 66/66 evidence bindings, bundle SHA PASS
F9 scoped F6-F7-F8 maturity: independent interval PASS
F9-Final version receipt: 5 producer fingerprints, 88 raw/normalized rows and artifact hashes PASS
F9-Final strict_replay_v1 PASS: mac-f10
F9-Final version receipt: 5 producer fingerprints, 88 raw/normalized rows and artifact hashes PASS
F9 independent recovery: 88/88 observations, 73 explicit edges, exact SHA-256 PASS
F9 independent analytic/algebraic checks: 66/66 PASS; MLP training decrease observed (not independent optimizer parity)
F9 independent intermotor network: 22/22 relations, 66/66 evidence bindings, bundle SHA PASS
F9 scoped F6-F7-F8 maturity: independent interval PASS
F9-Final generalized native capture: 285 records T=[1.000000,1.000000]
F9-Final generalized native capture: 28 records T=[1.000000,1.000000]
F9-Final stale prototype calibration rejected PASS
F9-Final generalized native capture: 98 records T=[1.000000,1.000000]
F9-Final equdif_rl: 285/285 recovered records, 48 explicit edges, evidence SHA PASS
F9-Final prototypes: 28/28 recovered records, 4 explicit edges, evidence SHA PASS
F9-Final meta: 98/98 recovered records, 24 explicit edges, evidence SHA PASS
F9-Final independent mathematical checks: 1401/1401 PASS; recovery/metadata checks 3477/3477 PASS
Policy cumulative reward (initial, trained): [(-10.752052290991045, -5.6162179122217655), (-10.199999999999998, -5.6162179122217655)]
Meta fixed/adaptive final loss: {'fixed': 1.1012352028399524, 'adaptive': 1.1422623687882114}
F9-Final scoped union: archives=4 nodes=210 points=24 relations=198 evidence_bindings=566 arcs=23 components=5
F9-Final scoped maturity: [0.340278,0.673611] ED/RM unknown
F9-Final ecosystem independent graph: 210 nodes, 198 relations, 566 evidence bindings, 24 points, 23 arcs, 5 components PASS
F9-Final ecosystem interval: 18/18 fields PASS; 4 embedded archives and complete SHA/framing PASS
F9-Final extended native protocol PASS: mac-f10
ADTR-F9-Final regression, pinned native execution, extended experiments and scoped integration PASS
F10 historical symbols 89/89 PASS
test_01_handshake_features (test_native_binding.NativeBindings.test_01_handshake_features) ... ok
test_02_legacy_r_profile_numbers (test_native_binding.NativeBindings.test_02_legacy_r_profile_numbers) ... ok
test_03_owned_report_independent_of_input (test_native_binding.NativeBindings.test_03_owned_report_independent_of_input) ... ok
test_04_release_and_invalid_keys (test_native_binding.NativeBindings.test_04_release_and_invalid_keys) ... ok
test_05_invalid_nonfinite_missing_values (test_native_binding.NativeBindings.test_05_invalid_nonfinite_missing_values) ... ok
test_06_missing_regression_is_explicit (test_native_binding.NativeBindings.test_06_missing_regression_is_explicit) ... ok
test_07_real_vmar_ml_m01_trace (test_native_binding.NativeBindings.test_07_real_vmar_ml_m01_trace) ... skipped 'optional vmar-ml Python package not installed'
test_08_m01_missing_gradient_is_not_imputed (test_native_binding.NativeBindings.test_08_m01_missing_gradient_is_not_imputed) ... ok
test_partial_installations (test_optional_dependencies.OptionalDependencyGate.test_partial_installations) ... ok
test_fixed_probe_and_native_gradient (test_rl_probe.F5ProbeContracts.test_fixed_probe_and_native_gradient) ... ok
test_native_rl_m01_integration_when_available (test_rl_probe.F5ProbeContracts.test_native_rl_m01_integration_when_available) ... skipped 'optional integration dependencies unavailable: vmar_ml'
test_small_bank_and_invalid_gamma (test_rl_probe.F5ProbeContracts.test_small_bank_and_invalid_gamma) ... ok
test_archive (test_scientific_consumer.ScientificTests.test_archive) ... ok
test_invalid (test_scientific_consumer.ScientificTests.test_invalid) ... ok
test_network (test_scientific_consumer.ScientificTests.test_network) ... ok

----------------------------------------------------------------------
Ran 15 tests in 0.442s

OK (skipped=2)
ADTR-F10 Python consumer and available optional integration gates PASS
ADTR-F10 native regression, fresh execution, symbol and Python consumer gates PASS
rubenmorevalencia@MacBook-Pro-de-Ruben vMAR.ADTR % ./build-f10/adtr_inspect network-summary \
  evidencia/F9_Final/extended/mac-f10/ecosystem.adtrnw
archives        4
nodes   210
points  24
relations       198
evidence        566
eligible        566
unknown 0
supported       198
refuted 0
conflict        0
structural_arcs 23
supported_arcs  23
structural_components   5
supported_components    5
density 0.041666666666666664
supported_density       0.041666666666666664
evidence_coverage       1
rubenmorevalencia@MacBook-Pro-de-Ruben vMAR.ADTR % python3 scripts/validate_f10_python.py build-f10
test_01_handshake_features (test_native_binding.NativeBindings.test_01_handshake_features) ... ok
test_02_legacy_r_profile_numbers (test_native_binding.NativeBindings.test_02_legacy_r_profile_numbers) ... ok
test_03_owned_report_independent_of_input (test_native_binding.NativeBindings.test_03_owned_report_independent_of_input) ... ok
test_04_release_and_invalid_keys (test_native_binding.NativeBindings.test_04_release_and_invalid_keys) ... ok
test_05_invalid_nonfinite_missing_values (test_native_binding.NativeBindings.test_05_invalid_nonfinite_missing_values) ... ok
test_06_missing_regression_is_explicit (test_native_binding.NativeBindings.test_06_missing_regression_is_explicit) ... ok
test_07_real_vmar_ml_m01_trace (test_native_binding.NativeBindings.test_07_real_vmar_ml_m01_trace) ... skipped 'optional vmar-ml Python package not installed'
test_08_m01_missing_gradient_is_not_imputed (test_native_binding.NativeBindings.test_08_m01_missing_gradient_is_not_imputed) ... ok
test_partial_installations (test_optional_dependencies.OptionalDependencyGate.test_partial_installations) ... ok
test_fixed_probe_and_native_gradient (test_rl_probe.F5ProbeContracts.test_fixed_probe_and_native_gradient) ... ok
test_native_rl_m01_integration_when_available (test_rl_probe.F5ProbeContracts.test_native_rl_m01_integration_when_available) ... skipped 'optional integration dependencies unavailable: vmar_ml'
test_small_bank_and_invalid_gamma (test_rl_probe.F5ProbeContracts.test_small_bank_and_invalid_gamma) ... ok
test_archive (test_scientific_consumer.ScientificTests.test_archive) ... ok
test_invalid (test_scientific_consumer.ScientificTests.test_invalid) ... ok
test_network (test_scientific_consumer.ScientificTests.test_network) ... ok

----------------------------------------------------------------------
Ran 15 tests in 0.185s

OK (skipped=2)
ADTR-F10 Python consumer and available optional integration gates PASS
rubenmorevalencia@MacBook-Pro-de-Ruben vMAR.ADTR % python3 scripts/validate_f10.py \
  build-f10 mac-f10-hf1
macOS deployment target: 15.7
Internal ctest changing into directory: /Users/rubenmorevalencia/Desktop/vMAR_Proyecto/vMAR.ADTR/build-f10
Test project /Users/rubenmorevalencia/Desktop/vMAR_Proyecto/vMAR.ADTR/build-f10
      Start  1: adtr_f2_contracts
 1/24 Test  #1: adtr_f2_contracts ................   Passed    0.01 sec
      Start  2: adtr_f3_dynamics
 2/24 Test  #2: adtr_f3_dynamics .................   Passed    0.01 sec
      Start  3: adtr_f4_ffi
 3/24 Test  #3: adtr_f4_ffi ......................   Passed    0.01 sec
      Start  4: adtr_f2_shared
 4/24 Test  #4: adtr_f2_shared ...................   Passed    0.01 sec
      Start  5: adtr_f3_shared
 5/24 Test  #5: adtr_f3_shared ...................   Passed    0.01 sec
      Start  6: adtr_f4_ffi_shared
 6/24 Test  #6: adtr_f4_ffi_shared ...............   Passed    0.01 sec
      Start  7: adtr_f6_maturity
 7/24 Test  #7: adtr_f6_maturity .................   Passed    0.01 sec
      Start  8: adtr_f6_maturity_shared
 8/24 Test  #8: adtr_f6_maturity_shared ..........   Passed    0.01 sec
      Start  9: adtr_f6_science
 9/24 Test  #9: adtr_f6_science ..................   Passed    0.01 sec
      Start 10: adtr_f6_science_shared
10/24 Test #10: adtr_f6_science_shared ...........   Passed    0.01 sec
      Start 11: adtr_f7_trajectory
11/24 Test #11: adtr_f7_trajectory ...............   Passed    0.01 sec
      Start 12: adtr_f7_trajectory_shared
12/24 Test #12: adtr_f7_trajectory_shared ........   Passed    0.01 sec
      Start 13: adtr_f7_archive
13/24 Test #13: adtr_f7_archive ..................   Passed    0.01 sec
      Start 14: adtr_f7_archive_shared
14/24 Test #14: adtr_f7_archive_shared ...........   Passed    0.01 sec
      Start 15: adtr_f8_network
15/24 Test #15: adtr_f8_network ..................   Passed    0.01 sec
      Start 16: adtr_f8_network_shared
16/24 Test #16: adtr_f8_network_shared ...........   Passed    0.01 sec
      Start 17: adtr_f8_final
17/24 Test #17: adtr_f8_final ....................   Passed    0.22 sec
      Start 18: adtr_f8_final_shared
18/24 Test #18: adtr_f8_final_shared .............   Passed    0.22 sec
      Start 19: adtr_f9_observation_static
19/24 Test #19: adtr_f9_observation_static .......   Passed    0.01 sec
      Start 20: adtr_f9_observation_shared
20/24 Test #20: adtr_f9_observation_shared .......   Passed    0.01 sec
      Start 21: adtr_f9_final_static
21/24 Test #21: adtr_f9_final_static .............   Passed    0.01 sec
      Start 22: adtr_f9_final_shared
22/24 Test #22: adtr_f9_final_shared .............   Passed    0.01 sec
      Start 23: adtr_f10_consumer_static
23/24 Test #23: adtr_f10_consumer_static .........   Passed    0.09 sec
      Start 24: adtr_f10_consumer_shared
24/24 Test #24: adtr_f10_consumer_shared .........   Passed    0.09 sec

100% tests passed, 0 tests failed out of 24

Total Test time (real) =   0.80 sec
F2: 345/345 coincide (referencia R archivada)
F3: 255/255 coincide (referencia R archivada)
F4: 104/104 archived records agree
F5: 312/312 archived records agree
historical.csv: 70/70 archived rows agree
science.csv: 12/12 archived rows agree
trajectory.csv: 72/72 archived rows agree
F7 independent Python graph reference: 72/72 PASS
F7 SHA-256 vs hashlib: 15/15 PASS
F7-Final trace/maturity independent Python: 152/152 PASS (8 scenarios)
F7-Final canonical binary: complete byte-for-byte PASS
F7-Final malformed/corrupt archive rejection: 10/10 PASS
ADTR-F7-Final native regression and independent Python gates PASS
ADTR-F8 independent Python: 5 scenarios, 110 fields PASS
ADTR-F8 regression and independent Python gates PASS
ADTR-F8-Final independent Python: 9 scenarios, 162 fields PASS
ADTR-F8-Final bundle independent SHA/framing PASS; malformed rejection 9/9 PASS
ADTR-F8-Final regression and independent Python gates PASS
F9 native capture: 88 samples T=[1.000000,1.000000]
F9 native capture: 43 samples T=[1.000000,1.000000]
F9 MLP-ML functional network: nodes=33 points=3 supported=22 arcs=2
F9 MLP-ML scoped maturity: [0.388889,0.722222], ED/RM unknown
F9 independent recovery: 88/88 observations, 73 explicit edges, exact SHA-256 PASS
F9 independent analytic/algebraic checks: 66/66 PASS; MLP training decrease observed (not independent optimizer parity)
F9 independent intermotor network: 22/22 relations, 66/66 evidence bindings, bundle SHA PASS
F9 scoped F6-F7-F8 maturity: independent interval PASS
ADTR-F9 archived native producer replay and F2-F8 regression PASS
F9 native capture: 88 samples T=[1.000000,1.000000]
F9 native capture: 43 samples T=[1.000000,1.000000]
F9 MLP-ML functional network: nodes=33 points=3 supported=22 arcs=2
F9 MLP-ML scoped maturity: [0.388889,0.722222], ED/RM unknown
F9 independent recovery: 88/88 observations, 73 explicit edges, exact SHA-256 PASS
F9 independent analytic/algebraic checks: 66/66 PASS; MLP training decrease observed (not independent optimizer parity)
F9 independent intermotor network: 22/22 relations, 66/66 evidence bindings, bundle SHA PASS
F9 scoped F6-F7-F8 maturity: independent interval PASS
F9-Final version receipt: 5 producer fingerprints, 88 raw/normalized rows and artifact hashes PASS
F9-Final strict_replay_v1 PASS: mac-f10-hf1
F9-Final version receipt: 5 producer fingerprints, 88 raw/normalized rows and artifact hashes PASS
F9 independent recovery: 88/88 observations, 73 explicit edges, exact SHA-256 PASS
F9 independent analytic/algebraic checks: 66/66 PASS; MLP training decrease observed (not independent optimizer parity)
F9 independent intermotor network: 22/22 relations, 66/66 evidence bindings, bundle SHA PASS
F9 scoped F6-F7-F8 maturity: independent interval PASS
F9-Final generalized native capture: 285 records T=[1.000000,1.000000]
F9-Final generalized native capture: 28 records T=[1.000000,1.000000]
F9-Final stale prototype calibration rejected PASS
F9-Final generalized native capture: 98 records T=[1.000000,1.000000]
F9-Final equdif_rl: 285/285 recovered records, 48 explicit edges, evidence SHA PASS
F9-Final prototypes: 28/28 recovered records, 4 explicit edges, evidence SHA PASS
F9-Final meta: 98/98 recovered records, 24 explicit edges, evidence SHA PASS
F9-Final independent mathematical checks: 1401/1401 PASS; recovery/metadata checks 3477/3477 PASS
Policy cumulative reward (initial, trained): [(-10.752052290991045, -5.6162179122217655), (-10.199999999999998, -5.6162179122217655)]
Meta fixed/adaptive final loss: {'fixed': 1.1012352028399524, 'adaptive': 1.1422623687882114}
F9-Final scoped union: archives=4 nodes=210 points=24 relations=198 evidence_bindings=566 arcs=23 components=5
F9-Final scoped maturity: [0.340278,0.673611] ED/RM unknown
F9-Final ecosystem independent graph: 210 nodes, 198 relations, 566 evidence bindings, 24 points, 23 arcs, 5 components PASS
F9-Final ecosystem interval: 18/18 fields PASS; 4 embedded archives and complete SHA/framing PASS
F9-Final extended native protocol PASS: mac-f10-hf1
ADTR-F9-Final regression, pinned native execution, extended experiments and scoped integration PASS
F10 historical symbols 89/89 PASS
test_01_handshake_features (test_native_binding.NativeBindings.test_01_handshake_features) ... ok
test_02_legacy_r_profile_numbers (test_native_binding.NativeBindings.test_02_legacy_r_profile_numbers) ... ok
test_03_owned_report_independent_of_input (test_native_binding.NativeBindings.test_03_owned_report_independent_of_input) ... ok
test_04_release_and_invalid_keys (test_native_binding.NativeBindings.test_04_release_and_invalid_keys) ... ok
test_05_invalid_nonfinite_missing_values (test_native_binding.NativeBindings.test_05_invalid_nonfinite_missing_values) ... ok
test_06_missing_regression_is_explicit (test_native_binding.NativeBindings.test_06_missing_regression_is_explicit) ... ok
test_07_real_vmar_ml_m01_trace (test_native_binding.NativeBindings.test_07_real_vmar_ml_m01_trace) ... skipped 'optional vmar-ml Python package not installed'
test_08_m01_missing_gradient_is_not_imputed (test_native_binding.NativeBindings.test_08_m01_missing_gradient_is_not_imputed) ... ok
test_partial_installations (test_optional_dependencies.OptionalDependencyGate.test_partial_installations) ... ok
test_fixed_probe_and_native_gradient (test_rl_probe.F5ProbeContracts.test_fixed_probe_and_native_gradient) ... ok
test_native_rl_m01_integration_when_available (test_rl_probe.F5ProbeContracts.test_native_rl_m01_integration_when_available) ... skipped 'optional integration dependencies unavailable: vmar_ml'
test_small_bank_and_invalid_gamma (test_rl_probe.F5ProbeContracts.test_small_bank_and_invalid_gamma) ... ok
test_archive (test_scientific_consumer.ScientificTests.test_archive) ... ok
test_invalid (test_scientific_consumer.ScientificTests.test_invalid) ... ok
test_network (test_scientific_consumer.ScientificTests.test_network) ... ok

----------------------------------------------------------------------
Ran 15 tests in 0.188s

OK (skipped=2)
ADTR-F10 Python consumer and available optional integration gates PASS
ADTR-F10 native regression, fresh execution, symbol and Python consumer gates PASS
```