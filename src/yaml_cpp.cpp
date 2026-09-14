module;

#include <yaml-cpp/yaml.h>

module yaml_cpp;

namespace yaml_cpp {

auto kind_of(const Node& node) noexcept -> node_kind
{
    switch (node.Type())
    {
    case ::YAML::NodeType::Undefined:
        return node_kind::undefined;
    case ::YAML::NodeType::Null:
        return node_kind::null;
    case ::YAML::NodeType::Scalar:
        return node_kind::scalar;
    case ::YAML::NodeType::Sequence:
        return node_kind::sequence;
    case ::YAML::NodeType::Map:
        return node_kind::map;
    }
    return node_kind::undefined;
}

auto emit(const Node& document) -> std::string
{
    ::YAML::Emitter emitter;
    emitter << document;
    return emitter.good() ? std::string{emitter.c_str()} : std::string{};
}

} // namespace yaml_cpp
