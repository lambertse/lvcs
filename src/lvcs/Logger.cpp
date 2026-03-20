#include "lvcs/Logger.h"

namespace lvcs {

LogLevel Logger::level_ = LogLevel::INFO;  // INFO by default

void Logger::setLevel(LogLevel level) { level_ = level; }

LogLevel Logger::getLevel() { return level_; }

}  // namespace lvcs
