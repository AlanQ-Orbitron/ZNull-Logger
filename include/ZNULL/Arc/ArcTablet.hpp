#pragma once

#include "ZNULL/Tablet/Tablet.hpp"

namespace ZNull {
class ArcTab : public Tablet {
  public:
    const static constexpr std::string TABLE_NAME   = "ZNull/Arc.toml";
    const static constexpr std::string NAME         = "Arc";
    const static constexpr std::string PROJECT_NAME = "Name";
    const static constexpr std::string BUILD_DIR    = "build";
    const static constexpr std::string TARGET       = "all";
    const static constexpr std::string MODE         = "Debug";
    const static constexpr std::string CXX_STANDARD = "23";
    const static constexpr std::string TEST_ENABLED = "ON";

    ArcTab() :
        Tablet(NAME,
               TABLE_NAME,
               {{PROJECT_NAME, "Name"},
                {BUILD_DIR, "build"},
                {TARGET, "all"},
                {MODE, "Debug"},
                {CXX_STANDARD, "23"},
                {CXX_STANDARD, "ON"}}) {}
};

}; // namespace ZNull
