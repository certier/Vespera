# Android JRE inspection tool

`inspect_android_jre.py` performs a static audit of an extracted Android JRE before the engine attempts to load it.

## Run

```sh
python3 tools/build-engine/inspect_android_jre.py \
  --java-home /path/to/extracted-jre \
  --abi arm64-v8a \
  --output build/jre-arm64-report.json
```

For x86_64, select `--abi x86_64`. The tool uses `llvm-readelf` when available, otherwise `readelf`; override the binary with `--readelf` or `LLVM_READELF`.

## What it checks

- JRE `JAVA_VERSION` metadata.
- Expected `libjli.so` and `libjvm.so` layout for the requested ABI.
- ELF64, little-endian format and architecture for the launcher libraries and bundled transitive dependencies.
- Export of `JLI_Launch` from `libjli.so`.
- Direct/transitive `DT_NEEDED` dependencies, `DT_RPATH` and `DT_RUNPATH`.
- Which dependencies are bundled inside the JRE, external to it, ambiguous or ABI-mismatched.

## Limitations

This is a static artifact audit. It does not decide whether an external dependency is an allowed Android public NDK library, whether Bionic will permit a path in the app linker namespace, or whether `dlopen`/JLI startup succeeds. Those remain UNVERIFIED until exercised on Android API 26+ devices/emulators for both ABIs. Never treat a successful report as proof that a JRE is launchable.

## Tests

```sh
python3 -m unittest discover -s tools/build-engine -p 'test_*.py' -v
```

Tests use synthetic ELF/readelf fixtures and do not substitute for a real runtime audit.
