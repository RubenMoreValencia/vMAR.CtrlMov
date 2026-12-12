cmake_minimum_required(VERSION 3.21)
project(vmar_ctrlmov VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

option(CTRLMOV_BUILD_TESTS "Build vMAR.CtrlMov contract tests" ON)
option(CTRLMOV_ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)

if(CTRLMOV_ENABLE_SANITIZERS AND CMAKE_C_COMPILER_ID MATCHES "Clang|GNU")
  add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
  add_link_options(-fsanitize=address,undefined)
endif()

find_package(vmar_numalg CONFIG REQUIRED)

add_library(vmar_ctrlmov src/ctrlmov.c)
add_library(vmar::ctrlmov ALIAS vmar_ctrlmov)
target_include_directories(vmar_ctrlmov
  PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
         $<INSTALL_INTERFACE:include>)
target_link_libraries(vmar_ctrlmov PUBLIC vmar::vmar_numalg m)
target_compile_options(vmar_ctrlmov PRIVATE -Wall -Wextra -Werror -pedantic)

include(GNUInstallDirs)
install(TARGETS vmar_ctrlmov EXPORT vmar_ctrlmovTargets
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT vmar_ctrlmovTargets NAMESPACE vmar:: DESTINATION
  ${CMAKE_INSTALL_LIBDIR}/cmake/vmar_ctrlmov)
include(CMakePackageConfigHelpers)
configure_package_config_file(cmake/vmar_ctrlmovConfig.cmake.in
  ${CMAKE_CURRENT_BINARY_DIR}/vmar_ctrlmovConfig.cmake
  INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/vmar_ctrlmov)
write_basic_package_version_file(
  ${CMAKE_CURRENT_BINARY_DIR}/vmar_ctrlmovConfigVersion.cmake
  VERSION ${PROJECT_VERSION} COMPATIBILITY SameMinorVersion)
install(FILES
  ${CMAKE_CURRENT_BINARY_DIR}/vmar_ctrlmovConfig.cmake
  ${CMAKE_CURRENT_BINARY_DIR}/vmar_ctrlmovConfigVersion.cmake
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/vmar_ctrlmov)

if(CTRLMOV_BUILD_TESTS)
  enable_testing()
  add_executable(ctrlmov_contract tests/test_ctrlmov.c)
  target_link_libraries(ctrlmov_contract PRIVATE vmar::ctrlmov m)
  target_compile_options(ctrlmov_contract PRIVATE -Wall -Wextra -Werror -pedantic)
  add_test(NAME ctrlmov_contract COMMAND ctrlmov_contract)
endif()
