package dev.vespera.engine

/**
 * Thin JNI binding. The app must invoke this from a dedicated worker/process,
 * never from the Compose/UI thread.
 */
object NativeEngine {
    init {
        System.loadLibrary("vespera_engine")
    }

    external fun nativeLaunch(configJson: String): String
}
