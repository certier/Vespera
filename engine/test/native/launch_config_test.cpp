#include "vespera/jvm_bootstrap.hpp"
#include <string>
#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (false)
int main() {
    vespera::LaunchConfig config;
    std::string error;
    const std::string valid = R"({"javaHome":"/data/jre","mainClass":"a.b.Main","classpath":["/data/game/a.jar","/data/game/b.jar"],"jvmArgs":["-Xmx2G","-Dname=hello\"world"],"gameArgs":["--username","Player"]})";
    CHECK(vespera::parse_launch_config(valid, config, error));
    CHECK(config.java_home == "/data/jre");
    CHECK(config.class_path == "/data/game/a.jar:/data/game/b.jar");
    CHECK(config.jvm_args.size() == 2);
    CHECK(config.jvm_args[1] == "-Dname=hello\"world");
    const std::string unicode = R"({"javaHome":"/data/jre","mainClass":"M","classpath":["/data/game/x"],"jvmArgs":[],"gameArgs":["\uD83D\uDE00"]})";
    CHECK(vespera::parse_launch_config(unicode, config, error));
    CHECK(config.game_args.size() == 1);
    CHECK(config.game_args[0] == "\xF0\x9F\x98\x80");
    CHECK(!vespera::parse_launch_config(R"({"javaHome":"/data/jre","javaHome":"y","mainClass":"M","classpath":["/data/game/x"],"jvmArgs":[],"gameArgs":[]})", config, error));
    CHECK(!vespera::parse_launch_config(R"({"javaHome":"/data/jre","mainClass":"M","classpath":[1],"jvmArgs":[],"gameArgs":[]})", config, error));
    CHECK(!vespera::parse_launch_config(R"({"javaHome":"/data/jre","mainClass":"M","classpath":[],"jvmArgs":[],"gameArgs":[]})", config, error));
    CHECK(!vespera::parse_launch_config(R"({"javaHome":"/data/jre","mainClass":"M","classpath":[""],"jvmArgs":[],"gameArgs":[]})", config, error));
    CHECK(!vespera::parse_launch_config(R"({"javaHome":"/data/jre","mainClass":"M","classpath":["/data/game/x"],"jvmArgs":[1],"gameArgs":[]})", config, error));
    CHECK(!vespera::parse_launch_config(R"({"javaHome":"/data/jre","mainClass":"M","classpath":["/data/game/x"],"jvmArgs":[],"gameArgs":[],})", config, error));
    CHECK(!vespera::parse_launch_config(R"({"javaHome":"/data/jre","mainClass":"M","classpath":["/data/game/x"],"jvmArgs":[],"gameArgs":["\uDE00"]})", config, error));
    CHECK(!vespera::parse_launch_config(R"({"javaHome":"relative/jre","mainClass":"M","classpath":["/data/game/x"],"jvmArgs":[],"gameArgs":[]})", config, error));
    CHECK(!vespera::parse_launch_config(R"({"javaHome":"/data/jre","mainClass":"M","classpath":["relative.jar"],"jvmArgs":[],"gameArgs":[]})", config, error));
    CHECK(!vespera::parse_launch_config(R"({"javaHome":"/data/jre","mainClass":"M","classpath":["/data/game/a.jar:/tmp/extra.jar"],"jvmArgs":[],"gameArgs":[]})", config, error));
    CHECK(!vespera::parse_launch_config(R"({"javaHome":"/data/jre:evil","mainClass":"M","classpath":["/data/game/x"],"jvmArgs":[],"gameArgs":[]})", config, error));
    CHECK(!vespera::parse_launch_config(R"({"javaHome":"/data/\u0000jre","mainClass":"M","classpath":["/data/game/x"],"jvmArgs":[],"gameArgs":[]})", config, error));
    CHECK(!vespera::parse_launch_config(R"({"javaHome":"/data/jre","mainClass":"M","classpath":["/data/game/\u0000x"],"jvmArgs":[],"gameArgs":[]})", config, error));
    CHECK(!vespera::parse_launch_config(R"({"javaHome":"/data/jre","mainClass":"M","classpath":["/data/game/x"],"jvmArgs":[],"gameArgs":[],"renderer":"gl4es"})", config, error));
    CHECK(!vespera::parse_launch_config(R"({"javaHome":"/data/jre","mainClass":"M","classpath":["/data/game/x"],"jvmArgs":[],"gameArgs":[],"logFd":3})", config, error));
    CHECK(!vespera::parse_launch_config(R"({"javaHome":"/data/jre","mainClass":"com/example/Main","classpath":["/data/game/x"],"jvmArgs":[],"gameArgs":[]})", config, error));
    CHECK(!vespera::parse_launch_config(R"({"javaHome":"/data/jre","mainClass":"com\\\\example\\\\Main","classpath":["/data/game/x"],"jvmArgs":[],"gameArgs":[]})", config, error));
    CHECK(!vespera::parse_launch_config(R"({"javaHome":"/data/jre","mainClass":"M","classpath":["/data/game/x"],"jvmArgs":["-Dname=\\u0000"],"gameArgs":[]})", config, error));
    CHECK(!vespera::parse_launch_config(R"({"javaHome":"/data/jre","mainClass":"M","classpath":["/data/game/x"],"jvmArgs":[],"gameArgs":["\\u0000"]})", config, error));
    std::string oversized = valid;
    oversized.append(1024 * 1024, ' ');
    CHECK(!vespera::parse_launch_config(oversized, config, error));
    return 0;
}
