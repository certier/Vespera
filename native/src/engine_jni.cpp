#include "vespera/jvm_bootstrap.hpp"
#include "vespera/log.hpp"
#include <jni.h>
#include <exception>
#include <string>
namespace {
jstring make_result(JNIEnv* env, const std::string& message) { return env->NewStringUTF(message.c_str()); }
}
extern "C" JNIEXPORT jstring JNICALL
Java_dev_vespera_engine_NativeEngine_nativeLaunch(JNIEnv* env, jobject, jstring config_json) {
    if (config_json == nullptr) return make_result(env, "ERROR: configJson is null");
    const char* chars = env->GetStringUTFChars(config_json, nullptr);
    if (chars == nullptr) return make_result(env, "ERROR: unable to read configJson");
    const std::string json(chars);
    env->ReleaseStringUTFChars(config_json, chars);
    try {
        vespera::LaunchConfig config;
        std::string error;
        if (!vespera::parse_launch_config(json, config, error)) {
            vespera::log(vespera::Level::Error, "VesperaConfig", error);
            return make_result(env, "ERROR[config]: " + error);
        }
        const int result = vespera::launch_jvm(config, error);
        if (result != 0) {
            vespera::log(vespera::Level::Error, "VesperaEngine", error);
            return make_result(env, "ERROR[" + std::to_string(result) + "]: " + error);
        }
        return make_result(env, "OK");
    } catch (const std::exception& exception) {
        vespera::log(vespera::Level::Error, "VesperaEngine", exception.what());
        return make_result(env, "ERROR[internal]: native exception");
    } catch (...) {
        vespera::log(vespera::Level::Error, "VesperaEngine", "unknown native exception");
        return make_result(env, "ERROR[internal]: unknown native exception");
    }
}
