package dev.vespera.core.version

/**
 * Evaluates Mojang library/argument rules for the current (or given) OS/arch/features.
 * Android is treated as "linux" for rule purposes (standard practice in existing launchers).
 */
object RuleEngine {

    data class Context(
        val osName: String = "linux",          // windows | osx | linux
        val osVersion: String? = null,
        val arch: String = "arm64",            // x86 | x86_64 | arm | arm64
        val features: Map<String, Boolean> = emptyMap()
    )

    fun isAllowed(rules: List<VersionJson.Rule>?, ctx: Context = Context()): Boolean {
        if (rules.isNullOrEmpty()) return true

        // Mojang rules: last matching rule wins; default disallow if any rules present and none match? 
        // Actual semantics: start with disallow if rules exist, then apply in order.
        // Common implementation used by most launchers:
        var allowed = false
        for (rule in rules) {
            if (matches(rule, ctx)) {
                allowed = rule.action == "allow"
            }
        }
        return allowed
    }

    private fun matches(rule: VersionJson.Rule, ctx: Context): Boolean {
        val os = rule.os
        if (os != null) {
            if (os.name != null && os.name != ctx.osName) return false
            if (os.arch != null && os.arch != ctx.arch) return false
            // version regex omitted for now (rarely used); treat as match if present
        }
        val features = rule.features
        if (features != null) {
            for ((k, v) in features) {
                if (ctx.features[k] != v) return false
            }
        }
        return true
    }

    /** Filter libraries that apply on this device. */
    fun filterLibraries(
        libraries: List<VersionJson.Library>,
        ctx: Context = Context()
    ): List<VersionJson.Library> =
        libraries.filter { isAllowed(it.rules, ctx) }
}
