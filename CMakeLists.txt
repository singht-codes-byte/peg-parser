cmake_minimum_required(VERSION 3.25)

project(PEG
    VERSION 1.0
    LANGUAGES CXX
)

# Define source and header files.
include(source_groups.cmake)

# Create executable.
add_executable(${PROJECT_NAME}
    ${PROJECT_SOURCES}
    ${PROJECT_HEADERS}
)

target_compile_features(${PROJECT_NAME}
    PRIVATE
        cxx_std_17
)

# Header search path.
target_include_directories(${PROJECT_NAME}
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)
