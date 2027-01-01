cmake_minimum_required(VERSION 3.16)
project(pro_i_scrypt VERSION 0.3.0 LANGUAGES C ASM)
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_library(proisc_lexer src/lexer.c)
target_include_directories(proisc_lexer PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
if(MSVC)
  target_compile_options(proisc_lexer PRIVATE /W4)
else()
  target_compile_options(proisc_lexer PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(proisc src/main.c)
target_link_libraries(proisc PRIVATE proisc_lexer)

# CPython is an optional embedded runtime. The lexer/compiler remains buildable
# on systems without Python development headers.
find_package(Python3 COMPONENTS Development QUIET)
if(Python3_Development_FOUND)
  target_sources(proisc PRIVATE src/python_runtime.c)
  target_link_libraries(proisc PRIVATE Python3::Python)
  target_compile_definitions(proisc PRIVATE PROISC_WITH_CPYTHON=1)
  message(STATUS "CPython embedding enabled: ${Python3_VERSION}")
else()
  message(STATUS "CPython development files not found; --python support disabled")
endif()

enable_testing()
add_executable(lexer_tests tests/test_lexer.c)
target_link_libraries(lexer_tests PRIVATE proisc_lexer)
add_test(NAME lexer_tests COMMAND lexer_tests)
add_test(NAME cli_check_valid
  COMMAND proisc --check ${CMAKE_CURRENT_SOURCE_DIR}/tests/cli_valid.proisc)
add_test(NAME cli_check_invalid
  COMMAND proisc --check ${CMAKE_CURRENT_SOURCE_DIR}/tests/cli_invalid.proisc)
set_tests_properties(cli_check_invalid PROPERTIES WILL_FAIL TRUE)

if(Python3_Development_FOUND)
  add_test(NAME cpython_runtime_smoke
    COMMAND proisc --python ${CMAKE_CURRENT_SOURCE_DIR}/tests/cpython_smoke.py)
endif()

if(CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|AMD64|amd64" AND NOT MSVC)
  add_library(proisc_x86_64_backend STATIC src/backend/x86_64/add_i64.S)
  add_executable(asm_backend_tests tests/test_asm_backend.c)
  target_link_libraries(asm_backend_tests PRIVATE proisc_x86_64_backend)
  add_test(NAME asm_backend_tests COMMAND asm_backend_tests)
endif()
