#pragma once

#include <CLI/CLI.hpp>
#include <cstdint>
#include <string>
#include <toml++/impl/toml_formatter.inl>
#include <vector>

namespace ZNull {

class Arc {
  private:
    struct CMAKEConfig {
        std::string build_dir;
        std::string target;
        std::string mode;
        std::string cxx_standard;
        std::string test_enabled;
        std::string project_name;
        CMAKEConfig(Arc *arc) {
            if (arc->readToml() != 0) { return; }

            build_dir    = arc->insertToml("Arc", "build_dir", "build");
            target       = arc->insertToml("Arc", "target", "all");
            mode         = arc->insertToml("Arc", "mode", "Debug");
            cxx_standard = arc->insertToml("Arc", "cxx_standard", "23");
            test_enabled = arc->insertToml("Arc", "test_enabled", "ON");
            project_name = arc->insertToml("Arc", "project_name", "Name");
        }
        int configure();
        int configure(std::vector<std::string> extra);
        int build();
        int build(std::vector<std::string> extra);
    };
    int argc;
    char **argv;
    uint32_t flags = 0;
    CLI::App app{"ZNull-Arc"};

    toml::table toml_table;

    int init();
    void add_flags();

    std::string target;
    enum class Mode {
        Debug,
        Release,
        Profile
    } mode = Mode::Debug;

  public:
    enum class Action : uint32_t {
        None   = 0,
        Setup  = 1 << 0,
        Config = 1 << 1,
        Clean  = 1 << 2,
        Test   = 1 << 3,
        Build  = 1 << 4,
        Run    = 1 << 5,
    };

    Arc(const int &argc, char *argv[]) : argc(argc), argv(argv) { init(); }
    Arc(const std::uint32_t &flags) : flags(flags) { actions(); };

    constexpr Arc &operator|=(Action action) {
        flags |= value(action);
        return *this;
    }

    operator uint32_t() const { return flags; }

  protected:
    constexpr uint32_t value(const Action &action) const {
        return static_cast<uint32_t>(action);
    }
    constexpr bool has(const Action &action) const {
        return (flags & value(action)) != 0;
    }
    void actions();

  private:
    int readToml();
    int writeToml();
    std::string insertToml(
        const std::string &name, const std::string &key,
        const std::string &fallback
    );

    void link_commands();
    void setup();
    void config();
    void ask_user(
        const std::string &name, const std::string &key,
        const std::string &fallback
    );
    void clean();
    void test();
    void build();
    void run();
};

}; // namespace ZNull
