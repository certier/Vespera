#include "vespera/jvm_bootstrap.hpp"
#include "vespera/log.hpp"
#include "vespera/utf8.hpp"

#include <jni.h>

#include <cstdint>
#include <exception>
#include <string>

namespace {

std::string to_jni_ascii(const std::string& message) {
    std::string safe;
    safe.reserve(message.size());
    for (const unsigned char byte : message) {
        safe.push_back(byte >= 0x20 && byte <= 0x7e ? static_cast<char>(byte) : '?');
    }
    return safe;
}

jstring make_result(JNIEnv* env, const std::string& message) {
    const std::string safe = to_jni_ascii(message);
    return env->NewStringUTF(safe.c_str());
}

class ScopedStringChars {
public:
    ScopedStringChars(JNIEnv* env, jstring value, const jchar* chars)
        : env_(env), value_(value), chars_(chars) {}
    ScopedStringChars(const ScopedStringChars&) = delete;
    ScopedStringChars& operator=(const ScopedStringChars&) = delete;

    ~ScopedStringChars() {
        if (chars_ != nullptr) {
            env_->ReleaseStringChars(value_, chars_);
        }
    }

private:
    JNIEnv* env_;
    jstring value_;
    const jchar* chars_;
};

}  // namespace

extern "C" JNIEXPORT jstring JNICALL
Java_dev_vespera_engine_NativeEngine_nativeLaunch(JNIEnv* env, jobject, jstring config_json) {
    if (config_json == nullptr) return make_result(env, "ERROR: configJson is null");

    static_assert(sizeof(jchar) == sizeof(std::uint16_t), "JNI jchar must be 16 bits");
    const jsize length = env->GetStringLength(config_json);
    if (length < 0 || static_cast<std::size_t>(length) > 1024 * 1024) {
        return make_result(env, "ERROR[config]: config exceeds 1 MiB");
    }

    const jchar* chars = env->GetStringChars(config_json, nullptr);
    if (chars == nullptr) return nullptr;
    const ScopedStringChars chars_guard(env, config_json, chars);

    try {
        std::string json;
        std::string conversion_error;
        if (!vespera::utf16_to_utf8(
                reinterpret_cast<const std::uint16_t*>(chars),
                static_cast<std::size_t>(length), json, conversion_error)) {
            return make_result(env, "ERROR[config]: " + conversion_error);
        }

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
