#pragma once
#include <string>
#include <vector>
namespace vespera {
struct LaunchConfig {
    std::string java_home;
    std::string main_class;
    std::string class_path;
    std::vector<std::string> jvm_args;
    std::vector<std::string> game_args;
};
bool parse_launch_config(const std::string& json, LaunchConfig& out, std::string& error);
int launch_jvm(const LaunchConfig& config, std::string& error);
}
