package dev.vespera.engine;

/** Minimal Java entry point used to validate JNI_CreateJavaVM and main dispatch. */
public final class BootstrapSmokeMain {
    private BootstrapSmokeMain() {}

    public static void main(String[] args) {
        System.out.println("VESPERA_JVM_BOOTSTRAP_OK");
        for (int i = 0; i < args.length; i++) {
            System.out.println("ARG[" + i + "]=" + args[i]);
        }
    }
}
