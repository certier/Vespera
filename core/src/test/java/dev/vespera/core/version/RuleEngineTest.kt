package dev.vespera.core.version

import org.junit.Assert.*
import org.junit.Test

class RuleEngineTest {

    private val linuxArm64 = RuleEngine.Context(osName = "linux", arch = "arm64")
    private val windowsX64 = RuleEngine.Context(osName = "windows", arch = "x86_64")

    @Test
    fun emptyRules_allowed() {
        assertTrue(RuleEngine.isAllowed(null, linuxArm64))
        assertTrue(RuleEngine.isAllowed(emptyList(), linuxArm64))
    }

    @Test
    fun allowLinux_matches() {
        val rules = listOf(
            VersionJson.Rule(action = "allow", os = VersionJson.OsRule(name = "linux"))
        )
        assertTrue(RuleEngine.isAllowed(rules, linuxArm64))
        assertFalse(RuleEngine.isAllowed(rules, windowsX64))
    }

    @Test
    fun disallowWindows_thenAllow() {
        val rules = listOf(
            VersionJson.Rule(action = "disallow", os = VersionJson.OsRule(name = "windows")),
            VersionJson.Rule(action = "allow")
        )
        assertTrue(RuleEngine.isAllowed(rules, linuxArm64))
        assertFalse(RuleEngine.isAllowed(rules, windowsX64))
    }

    @Test
    fun featureRule() {
        val rules = listOf(
            VersionJson.Rule(
                action = "allow",
                features = mapOf("is_demo_user" to true)
            )
        )
        val withFeature = linuxArm64.copy(features = mapOf("is_demo_user" to true))
        assertTrue(RuleEngine.isAllowed(rules, withFeature))
        assertFalse(RuleEngine.isAllowed(rules, linuxArm64))
    }

    @Test
    fun filterLibraries() {
        val libs = listOf(
            VersionJson.Library(name = "always"),
            VersionJson.Library(
                name = "linux-only",
                rules = listOf(VersionJson.Rule(action = "allow", os = VersionJson.OsRule(name = "linux")))
            ),
            VersionJson.Library(
                name = "windows-only",
                rules = listOf(VersionJson.Rule(action = "allow", os = VersionJson.OsRule(name = "windows")))
            )
        )
        val filtered = RuleEngine.filterLibraries(libs, linuxArm64)
        assertEquals(2, filtered.size)
        assertTrue(filtered.any { it.name == "always" })
        assertTrue(filtered.any { it.name == "linux-only" })
    }
}
