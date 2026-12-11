# GPU driver integration boundary

The engine does not vendor Mesa, Turnip, or libadrenotools. This directory is reserved for the driver package manager and runtime activation layer.

The first implementation must:
1. Pin the exact upstream libadrenotools commit and license text before adding headers or calling its API.
2. Validate downloaded package SHA-256 and manifest fields before extraction.
3. Restrict extraction to app-private storage and reject path traversal.
4. Check Android API and minimum Adreno generation before activation.
5. Load the driver only in the game process and log the resolved library path plus successful device creation.

No driver is reported as installed or active by the current JNI bootstrap.
