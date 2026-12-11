package dev.vespera.core.version

import kotlinx.serialization.SerialName
import kotlinx.serialization.Serializable
import kotlinx.serialization.json.JsonElement

/**
 * Minecraft version JSON (per-version metadata from the manifest URL).
 * Fields needed for launch, libraries, assets, javaVersion.
 */
@Serializable
data class VersionJson(
    val id: String,
    val inheritsFrom: String? = null,
    val mainClass: String? = null,
    val minecraftArguments: String? = null, // legacy
    val arguments: Arguments? = null,
    val libraries: List<Library> = emptyList(),
    val assetIndex: AssetIndex? = null,
    val assets: String? = null,
    val javaVersion: JavaVersion? = null,
    val downloads: Downloads? = null,
    val logging: Logging? = null,
    val type: String? = null,
    val time: String? = null,
    val releaseTime: String? = null,
    val minimumLauncherVersion: Int? = null,
    val complianceLevel: Int? = null
) {
    @Serializable
    data class Arguments(
        val game: List<JsonElement> = emptyList(),
        val jvm: List<JsonElement> = emptyList()
    )

    @Serializable
    data class Library(
        val name: String,
        val downloads: LibraryDownloads? = null,
        val rules: List<Rule>? = null,
        val natives: Map<String, String>? = null,
        val extract: Extract? = null
    )

    @Serializable
    data class LibraryDownloads(
        val artifact: Artifact? = null,
        val classifiers: Map<String, Artifact>? = null
    )

    @Serializable
    data class Artifact(
        val path: String? = null,
        val sha1: String? = null,
        val size: Long? = null,
        val url: String? = null
    )

    @Serializable
    data class Rule(
        val action: String, // allow | disallow
        val os: OsRule? = null,
        val features: Map<String, Boolean>? = null
    )

    @Serializable
    data class OsRule(
        val name: String? = null, // windows | osx | linux
        val version: String? = null,
        val arch: String? = null
    )

    @Serializable
    data class Extract(
        val exclude: List<String> = emptyList()
    )

    @Serializable
    data class AssetIndex(
        val id: String,
        val sha1: String,
        val size: Long,
        val totalSize: Long? = null,
        val url: String
    )

    @Serializable
    data class JavaVersion(
        val component: String, // java-runtime-alpha | java-runtime-beta | java-runtime-delta | jre-legacy | ...
        val majorVersion: Int
    )

    @Serializable
    data class Downloads(
        val client: Artifact? = null,
        @SerialName("client_mappings") val clientMappings: Artifact? = null,
        val server: Artifact? = null,
        @SerialName("server_mappings") val serverMappings: Artifact? = null
    )

    @Serializable
    data class Logging(
        val client: LoggingClient? = null
    )

    @Serializable
    data class LoggingClient(
        val argument: String,
        val file: Artifact,
        val type: String
    )
}
