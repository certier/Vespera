package dev.vespera.core.version

import org.junit.Assert.*
import org.junit.Test

class LibraryResolverTest {

    private val resolver = LibraryResolver(
        RuleEngine.Context(osName = "linux", arch = "arm64")
    )

    @Test
    fun resolvesPlainArtifact() {
        val libs = listOf(
            VersionJson.Library(
                name = "com.example:lib:1.0",
                downloads = VersionJson.LibraryDownloads(
                    artifact = VersionJson.Artifact(
                        path = "com/example/lib/1.0/lib-1.0.jar",
                        sha1 = "abc",
                        size = 10,
                        url = "https://libraries.minecraft.net/com/example/lib/1.0/lib-1.0.jar"
                    )
                )
            )
        )
        val resolved = resolver.resolve(libs)
        assertEquals(1, resolved.size)
        assertEquals("com.example:lib:1.0", resolved[0].name)
        assertEquals("abc", resolved[0].sha1)
    }

    @Test
    fun skipsDisallowedOs() {
        val libs = listOf(
            VersionJson.Library(
                name = "com.example:win:1.0",
                rules = listOf(
                    VersionJson.Rule(action = "allow", os = VersionJson.OsRule(name = "windows"))
                ),
                downloads = VersionJson.LibraryDownloads(
                    artifact = VersionJson.Artifact(
                        path = "x",
                        url = "https://example.com/x.jar",
                        sha1 = "x"
                    )
                )
            )
        )
        assertTrue(resolver.resolve(libs).isEmpty())
    }
}
