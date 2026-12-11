package dev.vespera.core.version

import org.junit.Assert.*
import org.junit.Test

class VersionParserTest {

    @Test
    fun parseMinimalManifest() {
        val raw = """
        {
          "latest": { "release": "1.21.4", "snapshot": "24w46a" },
          "versions": [
            {
              "id": "1.21.4",
              "type": "release",
              "url": "https://example.com/1.21.4.json",
              "time": "2024-12-01T00:00:00+00:00",
              "releaseTime": "2024-12-01T00:00:00+00:00",
              "sha1": "abc123",
              "complianceLevel": 1
            }
          ]
        }
        """.trimIndent()

        val m = VersionParser.parseManifest(raw)
        assertEquals("1.21.4", m.latest.release)
        assertEquals(1, m.versions.size)
        assertEquals("1.21.4", m.versions[0].id)
        assertEquals("abc123", m.versions[0].sha1)
    }

    @Test
    fun parseVersionJson_withJavaVersionAndLibraries() {
        val raw = """
        {
          "id": "1.21.4",
          "mainClass": "net.minecraft.client.main.Main",
          "javaVersion": { "component": "java-runtime-delta", "majorVersion": 21 },
          "libraries": [
            {
              "name": "com.example:lib:1.0",
              "downloads": {
                "artifact": {
                  "path": "com/example/lib/1.0/lib-1.0.jar",
                  "sha1": "deadbeef",
                  "size": 1234,
                  "url": "https://libraries.minecraft.net/com/example/lib/1.0/lib-1.0.jar"
                }
              }
            }
          ],
          "assetIndex": {
            "id": "19",
            "sha1": "assetsha",
            "size": 400000,
            "totalSize": 300000000,
            "url": "https://example.com/assetindex"
          },
          "downloads": {
            "client": {
              "sha1": "clientsha",
              "size": 25000000,
              "url": "https://example.com/client.jar"
            }
          }
        }
        """.trimIndent()

        val v = VersionParser.parseVersionJson(raw)
        assertEquals("1.21.4", v.id)
        assertEquals(21, v.javaVersion?.majorVersion)
        assertEquals("java-runtime-delta", v.javaVersion?.component)
        assertEquals(1, v.libraries.size)
        assertEquals("deadbeef", v.libraries[0].downloads?.artifact?.sha1)
        assertEquals("19", v.assetIndex?.id)
        assertEquals("clientsha", v.downloads?.client?.sha1)
    }
}
