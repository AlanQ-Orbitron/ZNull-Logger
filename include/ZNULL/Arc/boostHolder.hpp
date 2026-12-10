#include <boost/asio/io_context.hpp>
#include <boost/process/v2/environment.hpp>
#include <boost/process/v2/process.hpp>
#include <boost/process/v2/stdio.hpp>

#include <iostream>
#include <string>
#include <vector>

namespace bp = boost::process::v2;

inline int run_process(const std::string &executable, const std::vector<std::string> &args) {
    try {
        boost::asio::io_context ctx;

        auto path = bp::environment::find_executable(executable);

        if (path.empty()) {
            std::cerr << "Executable not found: " << executable << '\n';
            return -1;
        }

        std::cout << "Executable: " << path << '\n';
        std::cout << "Arguments:\n";

        for (const auto &arg : args) {
            std::cout << "  " << arg << '\n';
        }

        bp::process proc(ctx, path, args);

        return proc.wait();

    } catch (const std::exception &e) {
        std::cerr << "Process error: " << e.what() << '\n';
        return -1;
    }
}
