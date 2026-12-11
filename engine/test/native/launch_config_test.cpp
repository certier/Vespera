#include "vespera/jvm_bootstrap.hpp"
#include <string>
#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (false)
int main() {
    vespera::LaunchConfig config;
    std::string error;
    const std::string valid = R"({"javaHome":"/data/jre","mainClass":"a.b.Main","classpath":["a.jar","b.jar"],"jvmArgs":["-Xmx2G","-Dname=hello\"world"],"gameArgs":["--username","Player"]})";
    CHECK(vespera::parse_launch_config(valid, config, error));
    CHECK(config.java_home == "/data/jre");
    CHECK(config.class_path == "a.jar:b.jar");
    CHECK(config.jvm_args.size() == 2);
    CHECK(config.jvm_args[1] == "-Dname=hello\"world");
    const std::string unicode = R"({"javaHome":"x","mainClass":"M","classpath":["x"],"jvmArgs":[],"gameArgs":["\uD83D\uDE00"]})";
    CHECK(vespera::parse_launch_config(unicode, config, error));
    CHECK(config.game_args.size() == 1);
    CHECK(config.game_args[0] == "\xF0\x9F\x98\x80");
    CHECK(!vespera::parse_launch_config(R"({"javaHome":"x","javaHome":"y","mainClass":"M","classpath":["x"],"jvmArgs":[],"gameArgs":[]})", config, error));
    CHECK(!vespera::parse_launch_config(R"({"javaHome":"x","mainClass":"M","classpath":[1],"jvmArgs":[],"gameArgs":[]})", config, error));
    CHECK(!vespera::parse_launch_config(R"({"javaHome":"x","mainClass":"M","classpath":[],"jvmArgs":[],"gameArgs":[]})", config, error));
    CHECK(!vespera::parse_launch_config(R"({"javaHome":"x","mainClass":"M","classpath":[""],"jvmArgs":[],"gameArgs":[]})", config, error));
    CHECK(!vespera::parse_launch_config(R"({"javaHome":"x","mainClass":"M","classpath":["x"],"jvmArgs":[1],"gameArgs":[]})", config, error));
    CHECK(!vespera::parse_launch_config(R"({"javaHome":"x","mainClass":"M","classpath":["x"],"jvmArgs":[],"gameArgs":[],})", config, error));
    CHECK(!vespera::parse_launch_config(R"({"javaHome":"x","mainClass":"M","classpath":["x"],"jvmArgs":[],"gameArgs":["\uDE00"]})", config, error));
    return 0;
}
