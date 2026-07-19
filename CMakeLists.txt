cmake_minimum_required(VERSION 3.10)
project(LabInstrumentPipeline CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

add_compile_options(-Wall -Wextra)

include_directories(include)

set(CORE_SOURCES
    src/Sample.cpp
    src/Sensor.cpp
    src/Assay.cpp
    src/ResultValidator.cpp
    src/Reader.cpp
)

# Core library shared by the main executable and the test binary,
# so the pipeline logic is only compiled once.
add_library(pipeline_core ${CORE_SOURCES})

add_executable(lab_pipeline src/main.cpp)
target_link_libraries(lab_pipeline PRIVATE pipeline_core)

enable_testing()
add_executable(run_tests tests/test_validator.cpp)
target_link_libraries(run_tests PRIVATE pipeline_core)
add_test(NAME ValidatorTests COMMAND run_tests)
