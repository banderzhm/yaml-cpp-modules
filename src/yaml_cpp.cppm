/**
 * @file yaml_cpp.cppm
 * @brief C++23 module facade for the stable yaml-cpp public API.
 *
 * yaml-cpp remains an ordinary compiled dependency. Its headers are isolated
 * in this global module fragment; importers receive named aliases instead of
 * preprocessor macros or a transitive include tree.
 */
module;

#include <yaml-cpp/yaml.h>

/**
 * @brief Imports the yaml-cpp facade without exposing yaml-cpp headers.
 */
export module yaml_cpp;

export namespace yaml_cpp {

/** @brief YAML document tree and parser entry points. */
using ::YAML::Load;
using ::YAML::LoadAll;
using ::YAML::LoadFile;
using ::YAML::Node;

/**
 * @brief Stable facade classification for a YAML node.
 */
enum class node_kind
{
    undefined,
    null,
    scalar,
    sequence,
    map
};

/**
 * @brief Classifies a YAML node without exposing yaml-cpp's nested enum.
 * @param node YAML node to inspect.
 * @return The stable facade node classification.
 */
auto kind_of(const Node& node) noexcept -> node_kind;

/**
 * @brief Serializes a YAML node using yaml-cpp's native emitter.
 * @param document YAML tree to serialize.
 * @return The emitted YAML text, or an empty string when yaml-cpp reports an
 * emitter failure.
 *
 * yaml-cpp's overloaded insertion operators are header-inline templates and
 * are intentionally kept out of the module surface. This stable function
 * avoids compiler-specific reachability behaviour for those operators.
 */
auto emit(const Node& document) -> std::string;

/** @brief yaml-cpp failures that callers may classify or handle. */
using ::YAML::Exception;
using ::YAML::ParserException;
using ::YAML::RepresentationException;
using ::YAML::BadFile;
using ::YAML::BadConversion;
using ::YAML::InvalidNode;
using ::YAML::InvalidScalar;
using ::YAML::BadDereference;
using ::YAML::BadSubscript;

} // namespace yaml_cpp
