#include "../../include/ZNULL/Arc/Arc.hpp"
#include "../../include/ZNULL/Arc/boostHolder.hpp"
#include <boost/process.hpp>
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <map>
#include <optional>
#include <string>
#include <thread>
#include <toml++/toml.h>
#include <vector>

using namespace ZNull;

int Arc::init() {
    add_flags();
    CLI11_PARSE(app, argc, argv);
    actions();
    return 0;
}

void Arc::add_flags() {

    app.add_flag("-s, --setup", [&](std::int64_t) { *this |= Arc::Action::Setup; });
    app.add_flag("-c, --conf, --config", [&](std::int64_t) { *this |= Arc::Action::Config; });
    app.add_flag("-t, --test", [&](std::int64_t) { *this |= Arc::Action::Test; });
    app.add_flag("-x, --clean", [&](std::int64_t) { *this |= Arc::Action::Clean; });
    app.add_flag("-b, --build", [&](std::int64_t) { *this |= Arc::Action::Build; });
    app.add_flag("-r, --run", [&](std::int64_t) { *this |= Arc::Action::Run; });

    app.add_option("--target", target, "Targets");
    app.add_option("-m,--mode", mode, "Build mode")
        ->transform(
            CLI::CheckedTransformer{std::map<std::string, Mode>{{"Debug", Mode::Debug}, {"Release", Mode::Release}, {"Profile", Mode::Profile}}}
        );
}

void Arc::actions() {
    if (has(Action::Setup)) { setup(); }
    if (has(Action::Config)) { config(); }
    if (has(Action::Test)) { std::cout << "Test" << std::endl; }
    if (has(Action::Clean)) { std::cout << "Clean" << std::endl; }
    if (has(Action::Build)) { build(); }
    if (has(Action::Run)) { run(); }
}

void remove_gitkeep() {
    for (const auto &entry : std::filesystem::recursive_directory_iterator(".")) {
        if (entry.is_regular_file() && entry.path().filename() == ".gitkeep") {
            std::error_code ec;
            std::filesystem::remove(entry.path(), ec);

            if (ec) { std::cerr << "Failed to remove " << entry.path() << ": " << ec.message() << '\n'; }
        }
    }
}

int Arc::readToml() {
    try {
        toml_table = toml::parse_file("ZNull/Arc.toml");
    } catch (const toml::parse_error &err) {
        std::cerr << "Parsing failed:\n" << err << '\n';
        toml_table = {};
        return 1;
    }
    return 0;
}

int Arc::writeToml() {

    std::ofstream make_file("ZNull/Arc.toml");

    if (!make_file) {
        std::cerr << "Failed to open Arc.toml for writing\n";
        return 1;
    }

    make_file << toml_table << '\n';
    if (!make_file) {
        std::cerr << "Failed to write Arc.toml\n";
        return 1;
    }
    return 0;
}

std::string Arc::insertToml(const std::string &name, const std::string &key, const std::string &fallback) {
    std::optional<std::string> toml_key = toml_table[name][key].value<std::string>();

    if (!toml_key) { return fallback; }
    return toml_key.value();
}

void Arc::setup() {
    remove_gitkeep();

    std::ifstream file("ZNull/Arc.toml");

    if (!file.good()) {
        std::filesystem::create_directories("ZNull");
        std::ofstream make_file("ZNull/Arc.toml");
        if (!make_file) {
            std::cerr << "Failed to open Arc.toml for writing\n";
            return;
        }
        make_file << "[Arc]\n"
                     "project_name = \"Name\"\n"
                     "build_dir = \"build\"\n"
                     "target = \"all\"\n"
                     "mode = \"Debug\"\n"
                     "cxx_standard = \"23\"\n"
                     "test_enabled = \"ON\"\n";
        make_file.close();
    }

    for (const auto &type : {"Debug", "Release", "Profile"}) {
        std::cout << "Configuring (" << type << ")...\n";

        CMAKEConfig config{this};
        config.mode = type;

        if (config.configure() != 0) {
            std::cerr << "Configuration failed!\n";
            return;
        }
    }
    link_commands();
}

void Arc::link_commands() {
    if (readToml() != 0) { return; }
    std::filesystem::path target = std::filesystem::path(insertToml("Arc", "build_dir", "build")) / "Debug" / "compile_commands.json";
    std::filesystem::path link   = "compile_commands.json";
    std::error_code e;
    std::filesystem::remove(link, e);
    e.clear();
    std::filesystem::create_symlink(target, link, e);
    if (e) { std::cerr << "Failed to create symlink: " << e.message() << '\n'; }
}

void Arc::ask_user(const std::string &name, const std::string &key, const std::string &fallback) {
    std::string value;
    std::string insert = insertToml(name, key, fallback);
    std::cout << insert;
    std::getline(std::cin, value);
    if (value.empty()) value = insert;

    if (!toml_table[name].is_table()) { toml_table.insert(name, toml::table{}); }
    toml_table[name].as_table()->insert_or_assign(key, value);
}

void Arc::config() {
    if (readToml() != 0) setup();

    ask_user("Arc", "project_name", "Name");
    ask_user("Arc", "build_dir", "build");
    ask_user("Arc", "target", "all");
    ask_user("Arc", "mode", "Debug");
    ask_user("Arc", "cxx_standard", "23");
    ask_user("Arc", "test_enabled", "ON");

    if (writeToml() != 0) return;
}

void Arc::test() {}

void Arc::build() {
    if (readToml() != 0) return;
    CMAKEConfig config{this};
    config.project_name = insertToml("Arc", "project_name", "Name");
    config.build_dir    = insertToml("Arc", "build_dir", "build");
    config.target       = target.empty() ? insertToml("Arc", "target", "all") : target;
    config.mode         = insertToml("Arc", "mode", "Debug");
    config.cxx_standard = insertToml("Arc", "cxx_standard", "23");
    config.test_enabled = insertToml("Arc", "test_enabled", "ON");

    if (config.configure() != 0 || config.build() != 0) {
        std::cerr << "Build failed" << std::endl;
        return;
    }
}

void Arc::run() {
    if (readToml() != 0) return;

    std::string executable = target.empty() || target == "all" ? insertToml("Arc", "project_name", "Name") : target;

    std::filesystem::path path = std::filesystem::path(insertToml("Arc", "build_dir", "build")) / insertToml("Arc", "mode", "Debug") / executable;

    if (!std::filesystem::exists(path)) {
        std::cerr << "Executable not found: " << path << '\n';
        return;
    }

    std::vector<std::string> args = app.remaining();

    run_process(path.string(), args);
}
int Arc::CMAKEConfig::configure() { return configure({}); }
int Arc::CMAKEConfig::configure(std::vector<std::string> extra) {
    std::vector<std::string> args{
        "-S",
        ".",
        "-B",
        std::format("{}/{}", build_dir, mode),
        std::format("-DPROJECT_NAME={}", project_name),
        std::format("-DCXX_STANDARD={}", cxx_standard),
        std::format("-DENABLE_TESTS={}", test_enabled),
        std::format("-DCMAKE_BUILD_TYPE={}", mode)
    };

    args.insert(args.end(), extra.begin(), extra.end());

    return run_process("cmake", args);
}
int Arc::CMAKEConfig::build() { return build({}); }
int Arc::CMAKEConfig::build(std::vector<std::string> extra) {
    std::vector<std::string> args{"--build", std::format("{}/{}", build_dir, mode)};

    if (!target.empty() && target != "all") {
        args.emplace_back("--target");
        args.emplace_back(target);
    }

    args.emplace_back("--parallel");
    args.emplace_back(std::to_string(std::thread::hardware_concurrency()));

    args.insert(args.end(), extra.begin(), extra.end());

    std::cout << "Running command:\ncmake ";

    for (const auto &arg : args) {
        std::cout << '"' << arg << "\" ";
    }

    std::cout << '\n' << std::flush;

    return run_process("cmake", args);
}
