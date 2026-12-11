# ADR-005: Adreno driver stack
Status: Proposed; no custom driver is activated by this milestone.

Integrate libadrenotools only after exact commit/API/license verification. Turnip/Mesa packages are external downloads with immutable manifest, SHA-256, ABI, minimum Android API, minimum Adreno generation, source commit and license. Verify digest before private extraction and activate only on compatible hardware. Mali/PowerVR use system drivers initially. Environment hints are not reliable GPU detection. Logs must prove library load and successful device creation before reporting active.
