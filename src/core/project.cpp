#include "scs/core/project.hpp"

namespace scs::core {

bool Project::is_valid() const noexcept {
    return !name.empty() && !format_version.empty();
}

std::string_view version() noexcept {
    return "0.1.0";
}

} // namespace scs::core
