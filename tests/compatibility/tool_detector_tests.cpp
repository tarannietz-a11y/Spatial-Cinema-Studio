#include "scs/compatibility/tool_detector.hpp"

#include <cassert>
#include <filesystem>
#include <fstream>
#include <string>

#ifndef _WIN32
#include <sys/stat.h>
#endif

int main() {
    namespace fs = std::filesystem;
    using scs::compatibility::detect_tools;
    using scs::compatibility::find_executable;

    const auto temporary_directory = fs::temp_directory_path() / "scs-tool-detector-tests";
    fs::remove_all(temporary_directory);
    fs::create_directories(temporary_directory);

#ifdef _WIN32
    const auto executable = temporary_directory / "blender.exe";
#else
    const auto executable = temporary_directory / "blender";
#endif

    {
        std::ofstream file(executable);
        file << "test executable";
    }

#ifndef _WIN32
    fs::permissions(
        executable,
        fs::perms::owner_read | fs::perms::owner_write | fs::perms::owner_exec
    );
#endif

    const auto found = find_executable(
#ifdef _WIN32
        "blender.exe",
#else
        "blender",
#endif
        temporary_directory.string()
    );
    assert(found.has_value());
    assert(fs::equivalent(*found, executable));

    assert(!find_executable("missing-tool", temporary_directory.string()).has_value());
    assert(!find_executable("", temporary_directory.string()).has_value());

    const auto tools = detect_tools(temporary_directory.string());
    assert(tools.size() == 4);
    assert(tools.front().name == "Blender");
    assert(tools.front().available());
    assert(!tools[1].available());

    fs::remove_all(temporary_directory);
    return 0;
}
