#pragma once

#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace scs::compatibility {

struct ToolStatus {
    std::string name;
    std::string executable;
    std::optional<std::filesystem::path> path;

    [[nodiscard]] bool available() const noexcept {
        return path.has_value();
    }
};

/// Find an executable in a PATH-style list of directories.
/// The search path is injected to keep this function deterministic and testable.
[[nodiscard]] std::optional<std::filesystem::path>
find_executable(std::string_view executable, std::string_view search_path);

/// Detect the external tools used by Spatial Cinema Studio.
[[nodiscard]] std::vector<ToolStatus>
detect_tools(std::string_view search_path);

} // namespace scs::compatibility
