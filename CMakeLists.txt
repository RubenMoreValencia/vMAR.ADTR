cmake_minimum_required(VERSION 3.21)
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
    src/ffi.c)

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
