# ADR-004: Renderer stack
Status: Proposed pending device evidence.

Use renderer providers with per-instance override and a GPU capability database. First spike: GL4ES-class OpenGL-to-GLES provider. Evaluate ANGLE as alternate; Zink over Vulkan and MobileGlues-class providers remain opt-in pending Android build, license and compatibility evidence. Fallback: device-rule preferred provider → GL4ES-class → system GLES. Probe actual EGL/GLES/Vulkan capabilities, not marketing names. Verify shader/mod compatibility across Adreno, Mali and PowerVR.
