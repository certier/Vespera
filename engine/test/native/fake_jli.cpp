#include <jni.h>
#include <cstring>
extern "C" JNIEXPORT jint JNICALL JLI_Launch(
    int argc, char** argv, int, const char**, int, const char**,
    const char* full_version, const char* dot_version,
    const char* program_name, const char* launcher_name,
    jboolean java_args, jboolean cp_wildcard, jboolean javaw, jint ergo) {
    const char* expected[] = {"java", "-Xmx256m", "-cp", "/tmp/vespera-game.jar", "example.Main", "--username", "Player One"};
    if (argv == nullptr || argv[argc] != nullptr) return 90;
    if (argc != 7 || std::strcmp(full_version, "21.0.5") != 0 ||
        std::strcmp(dot_version, "21") != 0 || std::strcmp(program_name, "java") != 0 ||
        std::strcmp(launcher_name, "openjdk") != 0 || java_args != JNI_FALSE ||
        cp_wildcard != JNI_TRUE || javaw != JNI_FALSE || ergo != 0) return 91;
    for (int i = 0; i < argc; ++i) if (std::strcmp(argv[i], expected[i]) != 0) return 92 + i;
    return 0;
}
