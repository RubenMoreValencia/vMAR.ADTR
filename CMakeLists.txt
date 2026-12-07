cmake_minimum_required(VERSION 3.21)
# The distribution tag is 1.0.0; native package/SONAME and FFI handshake remain 0.3.0 / 0 / 1.0.
project(vmar_adtr VERSION 0.3.0 LANGUAGES C)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(VMAR_ADTR_BUILD_SHARED "Build optional shared C23 library" ON)
option(VMAR_ADTR_BUILD_TESTS "Build ADTR-F2/F3/F4 unit and fixture tests" ON)

set(VMAR_ADTR_SOURCES
    src/model.c
    src/transformations.c
    src/metrics.c
    src/graph.c
    src/dynamics.c
    src/ffi.c
    src/maturity.c
    src/maturity_science.c
    src/trajectory.c
    src/trajectory_sha256.c
    src/trajectory_archive.c
    src/relational_network.c
    src/network_science.c
    src/engine_observation.c
    src/engine_observation_v2.c
    src/consumer.c)

function(vmar_adtr_common target)
  set_target_properties(${target} PROPERTIES C_STANDARD 23 C_STANDARD_REQUIRED YES C_EXTENSIONS NO)
  target_include_directories(${target} PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
  if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang|AppleClang")
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Werror)
  endif()
endfunction()

add_library(vmar_adtr STATIC ${VMAR_ADTR_SOURCES})
add_library(vmar_adtr::static ALIAS vmar_adtr)
set_target_properties(vmar_adtr PROPERTIES OUTPUT_NAME vmar_adtr EXPORT_NAME static)
vmar_adtr_common(vmar_adtr)
if(UNIX AND NOT APPLE)
  target_link_libraries(vmar_adtr PUBLIC m)
endif()

if(VMAR_ADTR_BUILD_SHARED)
  add_library(vmar_adtr_shared SHARED ${VMAR_ADTR_SOURCES})
  set_target_properties(vmar_adtr_shared PROPERTIES OUTPUT_NAME vmar_adtr
    EXPORT_NAME shared VERSION ${PROJECT_VERSION} SOVERSION ${PROJECT_VERSION_MAJOR})
  add_library(vmar_adtr::shared ALIAS vmar_adtr_shared)
  vmar_adtr_common(vmar_adtr_shared)
  if(UNIX AND NOT APPLE)
    target_link_libraries(vmar_adtr_shared PUBLIC m)
  endif()
endif()

if(VMAR_ADTR_BUILD_TESTS)
  enable_testing()
  add_executable(test_adtr tests/test_adtr.c)
  target_link_libraries(test_adtr PRIVATE vmar_adtr)
  if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang|AppleClang")
    target_compile_options(test_adtr PRIVATE -Wall -Wextra -Wpedantic -Werror)
  endif()
  add_test(NAME adtr_f2_contracts COMMAND test_adtr)

  add_executable(test_dynamics tests/test_dynamics.c)
  target_link_libraries(test_dynamics PRIVATE vmar_adtr)
  add_test(NAME adtr_f3_dynamics COMMAND test_dynamics)

  add_executable(test_ffi tests/test_ffi.c)
  target_link_libraries(test_ffi PRIVATE vmar_adtr)
  add_test(NAME adtr_f4_ffi COMMAND test_ffi)

  if(VMAR_ADTR_BUILD_SHARED)
    add_executable(test_adtr_shared tests/test_adtr.c)
    target_link_libraries(test_adtr_shared PRIVATE vmar_adtr_shared)
    add_test(NAME adtr_f2_shared COMMAND test_adtr_shared)
    add_executable(test_dynamics_shared tests/test_dynamics.c)
    target_link_libraries(test_dynamics_shared PRIVATE vmar_adtr_shared)
    add_test(NAME adtr_f3_shared COMMAND test_dynamics_shared)
    add_executable(test_ffi_shared tests/test_ffi.c)
    target_link_libraries(test_ffi_shared PRIVATE vmar_adtr_shared)
    add_test(NAME adtr_f4_ffi_shared COMMAND test_ffi_shared)
  endif()

  add_executable(test_maturity tests/test_maturity.c)
  target_link_libraries(test_maturity PRIVATE vmar_adtr)
  add_test(NAME adtr_f6_maturity COMMAND test_maturity)
  if(VMAR_ADTR_BUILD_SHARED)
    add_executable(test_maturity_shared tests/test_maturity.c)
    target_link_libraries(test_maturity_shared PRIVATE vmar_adtr_shared)
    add_test(NAME adtr_f6_maturity_shared COMMAND test_maturity_shared)
  endif()
  add_executable(test_maturity_science tests/test_maturity_science.c)
  target_link_libraries(test_maturity_science PRIVATE vmar_adtr)
  add_test(NAME adtr_f6_science COMMAND test_maturity_science)
  if(VMAR_ADTR_BUILD_SHARED)
    add_executable(test_maturity_science_shared tests/test_maturity_science.c)
    target_link_libraries(test_maturity_science_shared PRIVATE vmar_adtr_shared)
    add_test(NAME adtr_f6_science_shared COMMAND test_maturity_science_shared)
  endif()
  add_executable(test_trajectory tests/test_trajectory.c)
  vmar_adtr_common(test_trajectory)
  target_link_libraries(test_trajectory PRIVATE vmar_adtr)
  add_test(NAME adtr_f7_trajectory COMMAND test_trajectory)
  if(VMAR_ADTR_BUILD_SHARED)
    add_executable(test_trajectory_shared tests/test_trajectory.c)
    vmar_adtr_common(test_trajectory_shared)
    target_link_libraries(test_trajectory_shared PRIVATE vmar_adtr_shared)
    add_test(NAME adtr_f7_trajectory_shared COMMAND test_trajectory_shared)
  endif()
  add_executable(test_trajectory_archive tests/test_trajectory_archive.c)
  vmar_adtr_common(test_trajectory_archive)
  target_link_libraries(test_trajectory_archive PRIVATE vmar_adtr)
  add_test(NAME adtr_f7_archive COMMAND test_trajectory_archive)
  if(VMAR_ADTR_BUILD_SHARED)
    add_executable(test_trajectory_archive_shared tests/test_trajectory_archive.c)
    vmar_adtr_common(test_trajectory_archive_shared)
    target_link_libraries(test_trajectory_archive_shared PRIVATE vmar_adtr_shared)
    add_test(NAME adtr_f7_archive_shared COMMAND test_trajectory_archive_shared)
  endif()
  add_executable(example_adtr_f7_final examples/c/06_archive.c)
  target_link_libraries(example_adtr_f7_final PRIVATE vmar_adtr)
  add_executable(example_adtr_f7 examples/c/05_generalized_trajectory.c)
  target_link_libraries(example_adtr_f7 PRIVATE vmar_adtr)
  add_executable(example_adtr_f6_science examples/c/04_scientific_maturity.c)
  target_link_libraries(example_adtr_f6_science PRIVATE vmar_adtr)
  add_executable(example_adtr_f6 examples/c/03_maturity.c)
  target_link_libraries(example_adtr_f6 PRIVATE vmar_adtr)
  add_executable(emit_adtr_f2 tests/emit_adtr_f2.c)
  target_link_libraries(emit_adtr_f2 PRIVATE vmar_adtr)
  add_executable(emit_adtr_f3 tests/emit_adtr_f3.c)
  target_link_libraries(emit_adtr_f3 PRIVATE vmar_adtr)
  add_executable(example_adtr_f2 examples/c/01_referential_network.c)
  target_link_libraries(example_adtr_f2 PRIVATE vmar_adtr)
  add_executable(example_adtr_f3 examples/c/02_dynamic_coupling.c)
  target_link_libraries(example_adtr_f3 PRIVATE vmar_adtr)
  add_executable(example_adtr_ffi examples/consumer_cmake/main.c)
  target_link_libraries(example_adtr_ffi PRIVATE vmar_adtr)
endif()

install(TARGETS vmar_adtr EXPORT vmar_adtrTargets ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
if(VMAR_ADTR_BUILD_SHARED)
  install(TARGETS vmar_adtr_shared EXPORT vmar_adtrTargets
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
endif()
install(DIRECTORY include/vmar_adtr DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT vmar_adtrTargets FILE vmar_adtrTargets.cmake NAMESPACE vmar_adtr::
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/vmar_adtr)
configure_package_config_file(
  cmake/vmar_adtrConfig.cmake.in
  "${CMAKE_CURRENT_BINARY_DIR}/vmar_adtrConfig.cmake"
  INSTALL_DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/vmar_adtr")
write_basic_package_version_file(
  "${CMAKE_CURRENT_BINARY_DIR}/vmar_adtrConfigVersion.cmake"
  VERSION ${PROJECT_VERSION} COMPATIBILITY SameMajorVersion)
install(FILES
  "${CMAKE_CURRENT_BINARY_DIR}/vmar_adtrConfig.cmake"
  "${CMAKE_CURRENT_BINARY_DIR}/vmar_adtrConfigVersion.cmake"
  DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/vmar_adtr")

if(VMAR_ADTR_BUILD_TESTS)
  add_executable(test_relational_network tests/test_relational_network.c)
  vmar_adtr_common(test_relational_network)
  target_link_libraries(test_relational_network PRIVATE vmar_adtr)
  add_test(NAME adtr_f8_network COMMAND test_relational_network)
  if(VMAR_ADTR_BUILD_SHARED)
    add_executable(test_relational_network_shared tests/test_relational_network.c)
    vmar_adtr_common(test_relational_network_shared)
    target_link_libraries(test_relational_network_shared PRIVATE vmar_adtr_shared)
    add_test(NAME adtr_f8_network_shared COMMAND test_relational_network_shared)
  endif()
  add_executable(example_adtr_f8 examples/c/07_relational_network.c)
  target_link_libraries(example_adtr_f8 PRIVATE vmar_adtr)
endif()
if(VMAR_ADTR_BUILD_TESTS)
  add_executable(test_network_science tests/test_network_science.c)
  vmar_adtr_common(test_network_science)
  target_link_libraries(test_network_science PRIVATE vmar_adtr)
  add_test(NAME adtr_f8_final COMMAND test_network_science)
  if(VMAR_ADTR_BUILD_SHARED)
    add_executable(test_network_science_shared tests/test_network_science.c)
    vmar_adtr_common(test_network_science_shared)
    target_link_libraries(test_network_science_shared PRIVATE vmar_adtr_shared)
    add_test(NAME adtr_f8_final_shared COMMAND test_network_science_shared)
  endif()
  add_executable(example_adtr_f8_final examples/c/08_network_science.c)
  target_link_libraries(example_adtr_f8_final PRIVATE vmar_adtr)
endif()
if(VMAR_ADTR_BUILD_TESTS)
  foreach(suffix IN ITEMS static shared)
    if(suffix STREQUAL "shared" AND NOT VMAR_ADTR_BUILD_SHARED)
      continue()
    endif()
    add_executable(test_engine_observation_${suffix} tests/test_engine_observation.c)
    vmar_adtr_common(test_engine_observation_${suffix})
    target_link_libraries(test_engine_observation_${suffix} PRIVATE vmar_adtr::${suffix})
    add_test(NAME adtr_f9_observation_${suffix} COMMAND test_engine_observation_${suffix})
  endforeach()
  add_executable(adtr_f9_capture adapters/f9/capture.c)
  vmar_adtr_common(adtr_f9_capture)
  target_link_libraries(adtr_f9_capture PRIVATE vmar_adtr)
endif()
if(VMAR_ADTR_BUILD_TESTS)
  add_executable(adtr_f9_intermotor adapters/f9/intermotor.c)
  vmar_adtr_common(adtr_f9_intermotor)
  target_link_libraries(adtr_f9_intermotor PRIVATE vmar_adtr)
endif()
if(VMAR_ADTR_BUILD_TESTS)
  foreach(suffix IN ITEMS static shared)
    if(suffix STREQUAL "shared" AND NOT VMAR_ADTR_BUILD_SHARED)
      continue()
    endif()
    add_executable(test_engine_v2_${suffix} tests/test_engine_observation_v2.c)
    vmar_adtr_common(test_engine_v2_${suffix})
    target_link_libraries(test_engine_v2_${suffix} PRIVATE vmar_adtr::${suffix})
    add_test(NAME adtr_f9_final_${suffix} COMMAND test_engine_v2_${suffix})
  endforeach()
endif()

# F10 read-only scientific consumer. Historical ABI and SONAME unchanged.
add_executable(adtr_inspect tools/adtr_inspect.c)
vmar_adtr_common(adtr_inspect)
target_link_libraries(adtr_inspect PRIVATE vmar_adtr)
install(TARGETS adtr_inspect RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
if(VMAR_ADTR_BUILD_TESTS)
  foreach(suffix IN ITEMS static shared)
    if(suffix STREQUAL "shared" AND NOT VMAR_ADTR_BUILD_SHARED)
      continue()
    endif()
    add_executable(test_consumer_${suffix} tests/test_consumer.c)
    vmar_adtr_common(test_consumer_${suffix})
    target_link_libraries(test_consumer_${suffix} PRIVATE vmar_adtr::${suffix})
    add_test(NAME adtr_f10_consumer_${suffix} COMMAND test_consumer_${suffix}
      "${CMAKE_CURRENT_SOURCE_DIR}/evidencia/F9_Final/extended/linux-final/equdif_rl.adtrar"
      "${CMAKE_CURRENT_SOURCE_DIR}/evidencia/F9_Final/extended/linux-final/ecosystem.adtrnw")
  endforeach()
endif()
install(FILES interfaces/R/adtr_scientific.R DESTINATION ${CMAKE_INSTALL_DATADIR}/vmar_adtr/R)
install(DIRECTORY docs/ DESTINATION ${CMAKE_INSTALL_DATADIR}/vmar_adtr/docs
        FILES_MATCHING PATTERN "*.md")
install(FILES VERSION RELEASE.json LICENSE CITATION.cff README.md README.es.md CHANGELOG.md
        DESTINATION ${CMAKE_INSTALL_DATADIR}/vmar_adtr)
install(DIRECTORY examples/consumer_f10 examples/consumer_cmake
        DESTINATION ${CMAKE_INSTALL_DATADIR}/vmar_adtr/examples)
