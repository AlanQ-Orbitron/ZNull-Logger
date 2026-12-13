#pragma once

#include <array>
#include <memory>
#include <spdlog/logger.h>
#include <spdlog/sinks/ansicolor_sink.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/spdlog-inl.h>
#include <string>

namespace ZNull {

enum class LogType {
    Trace,
    Debug,
    Info,
    Warn,
    Error,
    Critical,
    _END
};

class Logger {
  public:
    Logger() :
        logger(std::make_shared<spdlog::logger>("ZNull")),
        error_file_sink(std::make_shared<spdlog::sinks::basic_file_sink_mt>(
            "logs/error.log"
        )),
        debug_file_sink(std::make_shared<spdlog::sinks::basic_file_sink_mt>(
            "logs/debug.log"
        )) {
        set_sink();
        logger_init();
    }

    Logger(
        const std::string &name
    ) :
        logger(std::make_shared<spdlog::logger>(name)),
        error_file_sink(std::make_shared<spdlog::sinks::basic_file_sink_mt>(
            "logs/error.log"
        )),
        debug_file_sink(std::make_shared<spdlog::sinks::basic_file_sink_mt>(
            "logs/debug.log"
        )) {
        set_sink();
        logger_init();
    }

    Logger(
        const std::string &name,
        const std::string &error_file,
        const std::string &debug_file
    ) :
        logger(std::make_shared<spdlog::logger>(name)),
        error_file_sink(
            std::make_shared<spdlog::sinks::basic_file_sink_mt>(error_file)
        ),
        debug_file_sink(
            std::make_shared<spdlog::sinks::basic_file_sink_mt>(debug_file)
        ) {
        set_sink();
        logger_init();
    }

    void log(
        LogType            type,
        const std::string &string
    );

  protected:
    std::shared_ptr<spdlog::logger> logger;

    void trace(
        const std::string &string
    ) {
        logger->log(spdlog::level::trace, string);
    };
    void debug(
        const std::string &string
    ) {
        logger->log(spdlog::level::debug, string);
    };
    void info(
        const std::string &string
    ) {
        logger->log(spdlog::level::info, string);
    };
    void warn(
        const std::string &string
    ) {
        logger->log(spdlog::level::warn, string);
    };
    void error(
        const std::string &string
    ) {
        logger->log(spdlog::level::err, string);
    };
    void critical(
        const std::string &string
    ) {
        logger->log(spdlog::level::critical, string);
    };

    inline static constexpr std::array<void (Logger::*)(const std::string &),
                                       static_cast<size_t>(LogType::_END)>
        logs = {&Logger::trace,
                &Logger::debug,
                &Logger::info,
                &Logger::warn,
                &Logger::error,
                &Logger::critical};

  private:
    std::shared_ptr<spdlog::sinks::ansicolor_stdout_sink_mt> console_sink =
        std::make_shared<spdlog::sinks::ansicolor_stdout_sink_mt>();
    std::shared_ptr<spdlog::sinks::basic_file_sink_mt> error_file_sink;
    std::shared_ptr<spdlog::sinks::basic_file_sink_mt> debug_file_sink;

    void set_sink() {
        error_file_sink->set_level(spdlog::level::warn);
        debug_file_sink->set_level(spdlog::level::debug);

        logger->sinks().push_back(console_sink);
        logger->sinks().push_back(error_file_sink);
        logger->sinks().push_back(debug_file_sink);
    }

    void logger_init() {
        logger->set_level(spdlog::level::trace);
        logger->set_pattern("%d.%m.%Y %T %^[%L]%$ [%n] | %v");
    }
};

} // namespace ZNull
