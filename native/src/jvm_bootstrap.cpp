#include "vespera/jvm_bootstrap.hpp"
#include "vespera/log.hpp"
#include <jni.h>
#include <dlfcn.h>
#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
namespace fs = std::filesystem;
namespace vespera {
namespace {
using JliLaunch = jint (*)(int, char**, int, const char**, int, const char**,
                           const char*, const char*, const char*, const char*,
                           jboolean, jboolean, jboolean, jint);
using UpdateLibraryPath = void (*)(char*);
struct RuntimeLayout { fs::path library_root; fs::path jli_library; fs::path jvm_library; };
bool find_runtime_layout(const fs::path& home, RuntimeLayout& layout, std::string& error) {
    std::vector<fs::path> roots;
#if defined(__aarch64__)
    roots = {home / "lib/aarch64", home / "lib/arm64", home / "lib"};
#elif defined(__x86_64__)
    roots = {home / "lib/x86_64", home / "lib/amd64", home / "lib"};
#else
    error = "unsupported build ABI for Android JRE"; return false;
#endif
    for (const auto& root : roots) {
        const std::vector<fs::path> jli_candidates = {root / "jli/libjli.so", root / "libjli.so"};
        for (const auto& candidate : jli_candidates) {
            std::error_code ec;
            if (!fs::is_regular_file(candidate, ec) || ec) continue;
            layout.library_root = root; layout.jli_library = candidate;
            const std::vector<fs::path> jvm_candidates = {root / "server/libjvm.so", root / "client/libjvm.so", root / "libjvm.so"};
            for (const auto& jvm : jvm_candidates) {
                ec.clear();
                if (fs::is_regular_file(jvm, ec) && !ec) { layout.jvm_library = jvm; return true; }
            }
        }
    }
    error = "could not locate ABI-matched libjli.so and libjvm.so under javaHome"; return false;
}
bool read_runtime_version(const fs::path& home, std::string& full, std::string& dot, std::string& error) {
    std::ifstream release(home / "release");
    if (!release) { error = "JRE release metadata file is missing"; return false; }
    std::string line;
    while (std::getline(release, line)) {
        constexpr const char* prefix = "JAVA_VERSION=\"";
        if (line.rfind(prefix, 0) != 0 || line.size() <= 14 || line.back() != '"') continue;
        full = line.substr(14, line.size() - 15); break;
    }
    if (full.empty()) { error = "JAVA_VERSION missing from JRE release metadata"; return false; }
    if (full.rfind("1.", 0) == 0) { const size_t end = full.find('.', 2); dot = end == std::string::npos ? full : full.substr(0, end); }
    else { const size_t end = full.find('.'); dot = end == std::string::npos ? full : full.substr(0, end); }
    return true;
}
bool update_android_library_path(const std::string& path, std::string& error) {
#if defined(__ANDROID__)
    void* libdl = dlopen("libdl.so", RTLD_NOW | RTLD_LOCAL);
    if (libdl == nullptr) { error = "unable to open libdl.so for Android linker path update"; return false; }
    dlerror();
    auto update = reinterpret_cast<UpdateLibraryPath>(dlsym(libdl, "android_update_LD_LIBRARY_PATH"));
    if (update == nullptr) { dlerror(); update = reinterpret_cast<UpdateLibraryPath>(dlsym(libdl, "__loader_android_update_LD_LIBRARY_PATH")); }
    if (update == nullptr) { error = "Android linker does not export a supported LD_LIBRARY_PATH update symbol"; return false; }
    std::string mutable_path = path; update(mutable_path.data());
#endif
    if (setenv("LD_LIBRARY_PATH", path.c_str(), 1) != 0) { error = "setenv(LD_LIBRARY_PATH) failed"; return false; }
    return true;
}
bool build_argv(const LaunchConfig& config, std::vector<std::string>& args, std::string& error) {
    args.clear(); args.reserve(4 + config.jvm_args.size() + config.game_args.size()); args.emplace_back("java");
    for (const auto& option : config.jvm_args) {
        if (option == "-cp" || option == "-classpath" || option == "--class-path" ||
            option.rfind("--class-path=", 0) == 0 || option.rfind("-Djava.class.path=", 0) == 0) {
            error = "classpath must be supplied only through the classpath array"; return false;
        }
        if (option.find('\0') != std::string::npos) { error = "NUL byte in JVM option"; return false; }
        args.push_back(option);
    }
    if (config.class_path.find('\0') != std::string::npos || config.main_class.find('\0') != std::string::npos) {
        error = "NUL byte in classPath or mainClass"; return false;
    }
    args.emplace_back("-cp"); args.push_back(config.class_path); args.push_back(config.main_class);
    for (const auto& argument : config.game_args) {
        if (argument.find('\0') != std::string::npos) { error = "NUL byte in game argument"; return false; }
        args.push_back(argument);
    }
    return true;
}
}
int launch_jvm(const LaunchConfig& config, std::string& error) {
    const fs::path home(config.java_home); RuntimeLayout layout;
    if (!find_runtime_layout(home, layout, error)) return 2;
    std::string full_version, dot_version;
    if (!read_runtime_version(home, full_version, dot_version, error)) return 2;
    if (setenv("JAVA_HOME", config.java_home.c_str(), 1) != 0) { error = "setenv(JAVA_HOME) failed"; return 2; }
    std::string path = (home / "bin").string();
    if (const char* current = std::getenv("PATH")) { if (*current != '\0') path += ":" + std::string(current); }
    if (setenv("PATH", path.c_str(), 1) != 0) { error = "setenv(PATH) failed"; return 2; }
    std::string library_path = layout.jli_library.parent_path().string() + ":" + layout.library_root.string() + ":" + layout.jvm_library.parent_path().string();
    if (const char* current = std::getenv("LD_LIBRARY_PATH")) { if (*current != '\0') library_path += ":" + std::string(current); }
    if (!update_android_library_path(library_path, error)) return 2;
#if defined(__ANDROID__)
    const char* jli_name = "libjli.so";
#else
    const char* jli_name = layout.jli_library.c_str();
#endif
    void* jli_handle = dlopen(jli_name, RTLD_LAZY | RTLD_GLOBAL);
    if (jli_handle == nullptr) { const char* detail = dlerror(); error = std::string("dlopen libjli.so failed: ") + (detail != nullptr ? detail : "unknown"); return 2; }
    dlerror();
    auto jli_launch = reinterpret_cast<JliLaunch>(dlsym(jli_handle, "JLI_Launch"));
    if (jli_launch == nullptr) { const char* detail = dlerror(); error = std::string("JLI_Launch symbol missing: ") + (detail != nullptr ? detail : "unknown"); return 2; }
    std::vector<std::string> arguments;
    if (!build_argv(config, arguments, error)) return 2;
    std::vector<std::vector<char>> storage; storage.reserve(arguments.size());
    for (const auto& argument : arguments) { storage.emplace_back(argument.begin(), argument.end()); storage.back().push_back('\0'); }
    std::vector<char*> argv; argv.reserve(storage.size());
    for (auto& argument : storage) argv.push_back(argument.data());
    const int argc = static_cast<int>(argv.size());
    argv.push_back(nullptr);
    log(Level::Info, "VesperaJLI", "Launching Java " + full_version + " main=" + config.main_class);
    const jint result = jli_launch(argc, argv.data(), 0, nullptr, 0, nullptr,
                                   full_version.c_str(), dot_version.c_str(), "java", "openjdk",
                                   JNI_FALSE, JNI_TRUE, JNI_FALSE, 0);
    if (result != 0) error = "JLI_Launch returned exit code " + std::to_string(result);
    return result;
}
}
