package dev.vespera.core.version

import kotlinx.serialization.SerialName
import kotlinx.serialization.Serializable

/**
 * Official Mojang version manifest (https://piston-meta.mojang.com/mc/game/version_manifest_v2.json).
 * VERIFY URL before production use.
 */
@Serializable
data class VersionManifest(
    val latest: Latest,
    val versions: List<VersionEntry>
) {
    @Serializable
    data class Latest(
        val release: String,
        val snapshot: String
    )

    @Serializable
    data class VersionEntry(
        val id: String,
        val type: String, // release | snapshot | old_beta | old_alpha
        val url: String,
        val time: String,
        val releaseTime: String,
        val sha1: String,
        val complianceLevel: Int = 0
    )
}
