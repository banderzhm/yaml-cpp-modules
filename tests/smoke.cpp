#include <string>

import yaml_cpp;

auto main() -> int
{
    try
    {
        const auto document = yaml_cpp::Load(R"(
service:
  name: orders
  port: 8080
)");
        if (!document["service"] ||
            yaml_cpp::kind_of(document["service"]) != yaml_cpp::node_kind::map ||
            document["service"]["name"].as<std::string>() != "orders" ||
            document["service"]["port"].as<int>() != 8080)
            return 1;

        const auto emitted = yaml_cpp::emit(document);
        return emitted.contains("orders") ? 0 : 1;
    }
    catch (const yaml_cpp::Exception&)
    {
        return 1;
    }
}
