#include "vespera/log.hpp"
#include <android/log.h>
namespace vespera { void log(Level l,const char* t,const std::string& m){int p=ANDROID_LOG_INFO;if(l==Level::Warn)p=ANDROID_LOG_WARN;else if(l==Level::Error)p=ANDROID_LOG_ERROR;__android_log_write(p,t,m.c_str());} }
