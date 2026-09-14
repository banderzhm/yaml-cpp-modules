module;

#include <yaml-cpp/yaml.h>

module yaml_cpp;

namespace yaml_cpp {

auto emit(const Node& document) -> std::string
{
    ::YAML::Emitter emitter;
    emitter << document;
    return emitter.good() ? std::string{emitter.c_str()} : std::string{};
}

} // namespace yaml_cpp
