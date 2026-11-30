#include "scs/compatibility/tool_detector.hpp"
#include "scs/core/project.hpp"

#include <cstdlib>
#include <iostream>
#include <string_view>

namespace {

int run_doctor() {
    const char* path_environment = std::getenv("PATH");
    const std::string_view search_path = path_environment ? path_environment : "";

    const auto tools = scs::compatibility::detect_tools(search_path);
    bool all_available = true;

    std::cout << "External tool compatibility\n";
    for (const auto& tool : tools) {
        std::cout << (tool.available() ? "[found] " : "[missing] ")
                  << tool.name;

        if (tool.path) {
            std::cout << ": " << tool.path->string();
        } else {
            all_available = false;
        }
        std::cout << '\n';
    }

    return all_available ? 0 : 1;
}

} // namespace

int main(int argc, char* argv[]) {
    if (argc > 1 && std::string_view(argv[1]) == "doctor") {
        return run_doctor();
    }

    std::cout << "Spatial Cinema Studio " << scs::core::version() << '\n';
    std::cout << "Run 'scs doctor' to inspect external tool availability.\n';
    return 0;
}
