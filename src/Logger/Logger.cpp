#include "../../include/ZNULL/Logger/Logger.hpp"

using namespace ZNull;
void Logger::log(
    LogType            type,
    const std::string &string
) {
    size_t index = static_cast<size_t>(type);

    if (index >= logs.size()) return;

    (this->*logs[index])(string);
}
