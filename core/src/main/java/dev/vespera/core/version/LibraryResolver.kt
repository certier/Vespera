package dev.vespera.core.version

/**
 * Resolves which library artifacts apply on the current device and produces
 * download descriptors (path, url, sha1, size).
 *
 * Android is treated as OS name "linux" for Mojang rules (standard practice).
 */
class LibraryResolver(
    private val ctx: RuleEngine.Context = RuleEngine.Context(osName = "linux", arch = detectArch())
) {
    data class ResolvedArtifact(
        val name: String,
        val path: String,
        val url: String,
        val sha1: String?,
        val size: Long?
    )

    fun resolve(libraries: List<VersionJson.Library>): List<ResolvedArtifact> {
        val allowed = RuleEngine.filterLibraries(libraries, ctx)
        val out = mutableListOf<ResolvedArtifact>()
        for (lib in allowed) {
            val artifact = lib.downloads?.artifact
            if (artifact != null && !artifact.url.isNullOrBlank()) {
                out += ResolvedArtifact(
                    name = lib.name,
                    path = artifact.path ?: pathFromName(lib.name),
                    url = artifact.url,
                    sha1 = artifact.sha1,
                    size = artifact.size
                )
            }
            // Natives: select classifier for current OS if present
            val nativesKey = lib.natives?.get(ctx.osName)
            if (nativesKey != null) {
                val nativeArt = lib.downloads?.classifiers?.get(nativesKey)
                if (nativeArt != null && !nativeArt.url.isNullOrBlank()) {
                    out += ResolvedArtifact(
                        name = "${lib.name}:natives",
                        path = nativeArt.path ?: pathFromName(lib.name, nativesKey),
                        url = nativeArt.url,
                        sha1 = nativeArt.sha1,
                        size = nativeArt.size
                    )
                }
            }
        }
        return out
    }

    private fun pathFromName(name: String, classifier: String? = null): String {
        // group:artifact:version[:classifier]
        val parts = name.split(':')
        if (parts.size < 3) return name.replace(':', '/')
        val group = parts[0].replace('.', '/')
        val artifact = parts[1]
        val version = parts[2]
        val file = if (classifier != null) {
            "$artifact-$version-$classifier.jar"
        } else {
            "$artifact-$version.jar"
        }
        return "$group/$artifact/$version/$file"
    }

    companion object {
        fun detectArch(): String {
            val arch = System.getProperty("os.arch")?.lowercase() ?: return "arm64"
            return when {
                arch.contains("aarch64") || arch.contains("arm64") -> "arm64"
                arch.contains("arm") -> "arm"
                arch.contains("x86_64") || arch.contains("amd64") -> "x86_64"
                arch.contains("x86") || arch.contains("i386") || arch.contains("i686") -> "x86"
                else -> "arm64"
            }
        }
    }
}
