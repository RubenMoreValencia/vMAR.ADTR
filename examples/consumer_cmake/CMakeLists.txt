cmake_minimum_required(VERSION 3.21)
project(vmar_adtr_external_consumer LANGUAGES C)

find_package(vmar_adtr 0.3 CONFIG REQUIRED)
add_executable(adtr_external_consumer main.c)
set_target_properties(adtr_external_consumer PROPERTIES
  C_STANDARD 23 C_STANDARD_REQUIRED YES C_EXTENSIONS NO)
target_link_libraries(adtr_external_consumer PRIVATE vmar_adtr::static)
