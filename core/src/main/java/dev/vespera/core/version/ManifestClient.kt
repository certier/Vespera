package dev.vespera.core.version

import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.withContext
import okhttp3.OkHttpClient
import okhttp3.Request
import java.util.concurrent.TimeUnit

/**
 * Fetches the official Mojang version manifest and individual version JSON files.
 *
 * VERIFY production URL before release builds:
 *   https://piston-meta.mojang.com/mc/game/version_manifest_v2.json
 *
 * Never caches Mojang game binaries; only metadata JSON.
 */
class ManifestClient(
    private val client: OkHttpClient = defaultClient(),
    private val manifestUrl: String = DEFAULT_MANIFEST_URL
) {
    companion object {
        const val DEFAULT_MANIFEST_URL =
            "https://piston-meta.mojang.com/mc/game/version_manifest_v2.json"

        fun defaultClient(): OkHttpClient =
            OkHttpClient.Builder()
                .connectTimeout(30, TimeUnit.SECONDS)
                .readTimeout(60, TimeUnit.SECONDS)
                .followRedirects(true)
                .build()
    }

    suspend fun fetchManifest(): VersionManifest = withContext(Dispatchers.IO) {
        val body = get(manifestUrl)
        VersionParser.parseManifest(body)
    }

    suspend fun fetchVersionJson(url: String): VersionJson = withContext(Dispatchers.IO) {
        val body = get(url)
        VersionParser.parseVersionJson(body)
    }

    suspend fun fetchVersionJson(entry: VersionManifest.VersionEntry): VersionJson =
        fetchVersionJson(entry.url)

    private fun get(url: String): String {
        val request = Request.Builder()
            .url(url)
            .header("User-Agent", "Vespera/0.1 (Android; +https://github.com/certier/Vespera)")
            .get()
            .build()
        client.newCall(request).execute().use { response ->
            if (!response.isSuccessful) {
                throw ManifestFetchException("HTTP ${response.code} for $url")
            }
            return response.body?.string()
                ?: throw ManifestFetchException("Empty body for $url")
        }
    }
}

class ManifestFetchException(message: String) : Exception(message)
