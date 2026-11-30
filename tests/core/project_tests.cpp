#include "scs/core/project.hpp"

#include <cassert>

int main() {
    const scs::core::Project valid{"Demo Project", "0.1"};
    const scs::core::Project invalid{"", "0.1"};

    assert(valid.is_valid());
    assert(!invalid.is_valid());
    assert(scs::core::version() == "0.1.0");
    return 0;
}
