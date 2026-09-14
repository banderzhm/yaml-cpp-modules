cmake_minimum_required(VERSION 3.28)

project(yaml_cpp_modules VERSION 0.1.0 LANGUAGES CXX)

include(FetchContent)
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(YAML_CPP_MODULES_BUILD_TESTS "Build yaml-cpp module smoke tests" ON)
option(YAML_CPP_MODULES_INSTALL "Install the yaml-cpp module facade" ${PROJECT_IS_TOP_LEVEL})
option(YAML_CPP_MODULES_USE_SYSTEM_YAML_CPP
    "Use an already installed yaml-cpp package instead of the pinned source" OFF)
set(YAML_CPP_MODULES_YAML_CPP_TAG "yaml-cpp-0.9.0" CACHE STRING
    "Pinned upstream yaml-cpp tag or commit")

if(YAML_CPP_MODULES_USE_SYSTEM_YAML_CPP)
    find_package(yaml-cpp CONFIG REQUIRED)
endif()
if(NOT TARGET yaml-cpp::yaml-cpp)
    if(YAML_CPP_MODULES_INSTALL)
        set(YAML_CPP_INSTALL ON CACHE BOOL "" FORCE)
    else()
        set(YAML_CPP_INSTALL OFF CACHE BOOL "" FORCE)
    endif()
    set(_yaml_cpp_fetch_options)
    if(NOT YAML_CPP_MODULES_INSTALL)
        list(APPEND _yaml_cpp_fetch_options EXCLUDE_FROM_ALL)
    endif()
    FetchContent_Declare(yaml-cpp
        GIT_REPOSITORY https://github.com/jbeder/yaml-cpp.git
        GIT_TAG ${YAML_CPP_MODULES_YAML_CPP_TAG}
        GIT_SHALLOW TRUE
        ${_yaml_cpp_fetch_options})
    set(YAML_CPP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(YAML_CPP_BUILD_TOOLS OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(yaml-cpp)
endif()

add_library(yaml_cpp)
add_library(yaml_cpp::yaml_cpp ALIAS yaml_cpp)
target_compile_features(yaml_cpp PUBLIC cxx_std_23)
target_sources(yaml_cpp
    PRIVATE src/yaml_cpp.cpp
    PUBLIC
        FILE_SET CXX_MODULES
        BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/src
        FILES src/yaml_cpp.cppm)
target_link_libraries(yaml_cpp PUBLIC yaml-cpp::yaml-cpp)

include(CTest)
if(BUILD_TESTING AND YAML_CPP_MODULES_BUILD_TESTS)
    add_executable(yaml_cpp_smoke tests/smoke.cpp)
    target_link_libraries(yaml_cpp_smoke PRIVATE yaml_cpp::yaml_cpp)
    add_test(NAME yaml_cpp_smoke COMMAND yaml_cpp_smoke)
endif()

if(YAML_CPP_MODULES_INSTALL)
    install(TARGETS yaml_cpp
        EXPORT yaml_cpp_modules_targets
        FILE_SET CXX_MODULES DESTINATION ${CMAKE_INSTALL_LIBDIR}/cxx/modules)
    install(EXPORT yaml_cpp_modules_targets
        FILE yaml_cpp_modules_targets.cmake
        NAMESPACE yaml_cpp::
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/yaml_cpp_modules)
    configure_package_config_file(
        ${CMAKE_CURRENT_SOURCE_DIR}/cmake/yaml_cpp_modules-config.cmake.in
        ${CMAKE_CURRENT_BINARY_DIR}/yaml_cpp_modules-config.cmake
        INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/yaml_cpp_modules)
    write_basic_package_version_file(
        ${CMAKE_CURRENT_BINARY_DIR}/yaml_cpp_modules-config-version.cmake
        VERSION ${PROJECT_VERSION}
        COMPATIBILITY SameMajorVersion)
    install(FILES
        ${CMAKE_CURRENT_BINARY_DIR}/yaml_cpp_modules-config.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/yaml_cpp_modules-config-version.cmake
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/yaml_cpp_modules)
endif()
