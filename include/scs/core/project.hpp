#pragma once

#include <string>
#include <string_view>

namespace scs::core {

/// Metadata for a Spatial Cinema Studio project.
struct Project {
    std::string name;
    std::string format_version{"0.1"};

    [[nodiscard]] bool is_valid() const noexcept;
};

[[nodiscard]] std::string_view version() noexcept;

} // namespace scs::core
