package dev.vespera.core.version

import kotlinx.serialization.json.Json
import kotlinx.serialization.json.JsonElement
import kotlinx.serialization.json.decodeFromJsonElement
import kotlinx.serialization.json.jsonObject
import kotlinx.serialization.json.jsonPrimitive

object VersionParser {

    val json = Json {
        ignoreUnknownKeys = true
        isLenient = true
        coerceInputValues = true
    }

    fun parseManifest(raw: String): VersionManifest =
        json.decodeFromString(VersionManifest.serializer(), raw)

    fun parseVersionJson(raw: String): VersionJson =
        json.decodeFromString(VersionJson.serializer(), raw)

    /**
     * Resolve argument list (game or jvm) into concrete strings under the given features.
     * Handles both plain strings and rule objects.
     */
    fun resolveArguments(
        elements: List<JsonElement>,
        features: Map<String, Boolean> = emptyMap(),
        osName: String = "linux",
        arch: String = "arm64"
    ): List<String> {
        val ctx = RuleEngine.Context(osName = osName, arch = arch, features = features)
        val out = mutableListOf<String>()
        for (el in elements) {
            when {
                el is kotlinx.serialization.json.JsonPrimitive && el.isString -> {
                    out += el.content
                }
                el is kotlinx.serialization.json.JsonObject -> {
                    val rulesEl = el["rules"]
                    val valueEl = el["value"]
                    if (rulesEl != null && valueEl != null) {
                        val rules = json.decodeFromJsonElement<List<VersionJson.Rule>>(rulesEl)
                        if (RuleEngine.isAllowed(rules, ctx)) {
                            when (valueEl) {
                                is kotlinx.serialization.json.JsonPrimitive -> out += valueEl.content
                                is kotlinx.serialization.json.JsonArray -> {
                                    valueEl.forEach { v ->
                                        if (v is kotlinx.serialization.json.JsonPrimitive) out += v.content
                                    }
                                }
                                else -> {}
                            }
                        }
                    }
                }
            }
        }
        return out
    }
}
