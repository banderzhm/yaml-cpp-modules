# yaml-cpp-modules

[![License: MITNC-1.0](https://img.shields.io/badge/License-MITNC--1.0-red.svg)](https://github.com/the-shop/mitnc/blob/main/LICENSE)

`yaml-cpp-modules` provides a C++23 named-module facade for the maintained
[yaml-cpp](https://github.com/jbeder/yaml-cpp) parser and emitter.

It intentionally does **not** fork yaml-cpp or copy its headers. yaml-cpp
continues to compile as its own library; this repository owns the module
boundary, compiler matrix, and a small stable exported surface.

## Use

```cpp
import std;
import yaml_cpp;

auto document = yaml_cpp::Load("service: orders");
auto name = document["service"].as<std::string>();
auto yaml = yaml_cpp::emit(document);
```

## CMake

```cmake
add_subdirectory(yaml-cpp-modules)
target_link_libraries(my_app PRIVATE yaml_cpp::yaml_cpp)
```

The project first uses an installed `yaml-cpp::yaml-cpp` package; otherwise it
fetches the pinned upstream `yaml-cpp-0.9.0` tag. Override the pinned revision
with `YAML_CPP_MODULES_YAML_CPP_TAG` only after the three-platform CI matrix
has passed.

Standalone builds install both the facade package and a fetched yaml-cpp
dependency. Embedders may set `YAML_CPP_MODULES_INSTALL=OFF` when their parent
project does not export targets that retain the facade as a link dependency.

## Design

- `src/yaml_cpp.cppm` is the only public module interface.
- yaml-cpp headers are in the global module fragment, so importer translation
  units do not include yaml-cpp headers or receive its macros.
- The facade exports the common parser, tree, exception API, and `emit(Node)`.
  yaml-cpp's header-inline emitter operators deliberately remain private: their
  reachability through named modules is compiler-sensitive.
- yaml-cpp remains the parser implementation and its own upstream test suite
  remains authoritative for YAML conformance.

## License

This adapter is MITNC-1.0 licensed. yaml-cpp is a separate MIT dependency; see its
upstream repository for its license and security process.
