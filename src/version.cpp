#include "uincampus/version.hpp"
#include "uincampus/config.hpp"

namespace uin {

std::string_view version() {
    return UIN_VERSION;
}

std::string_view typeCompilation() {
    return UIN_BUILD_TYPE;
}

std::string_view compilateur() {
    return UIN_COMPILER;
}

} // namespace uin
