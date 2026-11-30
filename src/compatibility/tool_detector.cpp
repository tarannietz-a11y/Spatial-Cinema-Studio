#include "scs/compatibility/tool_detector.hpp"

#include <cstdlib>
#include <iterator>
#include <string>
#include <system_error>

#ifdef _WIN32
constexpr char path_separator = ';';
#else
constexpr char path_separator = ':';
#endif

namespace scs::compatibility {
namespace {

bool is_executable_file(const std::filesystem::path& candidate) {
    std::error_code error;
    if (!std::filesystem::is_regular_file(candidate, error) || error) {
        return false;
    }

#ifdef _WIN32
    return true;
#else
    const auto permissions = std::filesystem::status(candidate, error).permissions();
    if (error) {
        return false;
    }

    using perms = std::filesystem::perms;
    constexpr auto executable_bits = perms::owner_exec | perms::group_exec | perms::others_exec;
    return (permissions & executable_bits) != perms::none;
#endif
}

} // namespace

std::optional<std::filesystem::path>
find_executable(std::string_view executable, std::string_view search_path) {
    if (executable.empty() || search_path.empty()) {
        return std::nullopt;
    }

    std::size_t begin = 0;
    while (begin <= search_path.size()) {
        const auto end = search_path.find(path_separator, begin);
        const auto directory = search_path.substr(
            begin,
            end == std::string_view::npos ? search_path.size() - begin : end - begin
        );

        if (!directory.empty()) {
            auto candidate = std::filesystem::path(directory) / executable;
            if (is_executable_file(candidate)) {
                return candidate;
            }
#ifdef _WIN32
            if (!candidate.has_extension()) {
                candidate += ".exe";
                if (is_executable_file(candidate)) {
                    return candidate;
                }
            }
#endif
        }

        if (end == std::string_view::npos) {
            break;
        }
        begin = end + 1;
    }

    return std::nullopt;
}

std::vector<ToolStatus> detect_tools(std::string_view search_path) {
    struct ToolDefinition {
        const char* name;
        const char* executable;
    };

    constexpr ToolDefinition tools[] = {
        {"Blender", "blender"},
        {"Kdenlive", "kdenlive"},
        {"FFmpeg", "ffmpeg"},
        {"MLT Framework", "melt"},
    };

    std::vector<ToolStatus> result;
    result.reserve(std::size(tools));

    for (const auto& tool : tools) {
        result.push_back({
            tool.name,
            tool.executable,
            find_executable(tool.executable, search_path)
        });
    }

    return result;
}

} // namespace scs::compatibility
