#pragma once
#include <string>
namespace vespera { enum class Level { Info, Warn, Error }; void log(Level,const char*,const std::string&); }
