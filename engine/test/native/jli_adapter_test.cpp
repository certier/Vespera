#include "vespera/jvm_bootstrap.hpp"
#include <filesystem>
#include <fstream>
#include <string>
int main() {
    namespace fs = std::filesystem;
    const fs::path home = fs::temp_directory_path() / "vespera-jli-adapter-test";
#if defined(__aarch64__)
    const fs::path lib = home / "lib/aarch64";
#else
    const fs::path lib = home / "lib/amd64";
#endif
    fs::remove_all(home);
    fs::create_directories(lib / "jli");
    fs::create_directories(lib / "server");
    std::ofstream(home / "release") << "JAVA_VERSION=\"21.0.5\"\n";
    std::ofstream(lib / "server/libjvm.so") << "fake";
    fs::copy_file(FAKE_JLI_PATH, lib / "jli/libjli.so", fs::copy_options::overwrite_existing);
    vespera::LaunchConfig config;
    config.java_home = home.string();
    config.main_class = "example.Main";
    config.class_path = "/tmp/vespera-game.jar";
    config.jvm_args = {"-Xmx256m"};
    config.game_args = {"--username", "Player One"};
    std::string error;
    const int result = vespera::launch_jvm(config, error);
    fs::remove_all(home);
    return result;
}
