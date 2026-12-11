# INTERFACE.md — Engine ↔ App Contract

**Status:** DRAFT (changes require mutual approval)
**Owner of engine side:** AGENT-A
**Owner of app side:** AGENT-B

## 1. Launch request (App → Engine)

JSON over JNI / Unix domain socket / binder (decide in ADR):

```json
{
  "instanceId": "uuid",
  "gameDir": "/path",
  "versionId": "1.21.4",
  "javaHome": "/path/to/jre",
  "mainClass": "net.minecraft.client.main.Main",
  "classpath": ["..."],
  "jvmArgs": ["-Xmx2G", "..."],
  "gameArgs": ["--username", "..."],
  "renderer": "gl4es|angle|zink|mobileglues",
  "driver": "system|turnip-xxx",
  "env": { "LIBGL_...": "..." },
  "logFd": 3
}
```

## 2. Exit codes
- 0 success
- 1 general failure
- 2 JVM init failure
- 3 renderer init failure
- 10+ reserved for crash analyzer

## 3. Log format
All lines: `LEVEL [tag] message` or Minecraft log4j style. Engine must forward hs_err and tombstone paths.

## 4. Config schema
(To be expanded by A)

**Approval required before any breaking change.**
