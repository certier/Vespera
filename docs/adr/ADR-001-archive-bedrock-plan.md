# ADR-001: Archive Old Bedrock / Wine Plan

## Status
Accepted — 2026-12-11

## Context
The original BedrockEG repository was created for a Bedrock/Wine-based approach. That plan is cancelled by the shared constitution. The product is now a pure Minecraft *Java Edition* launcher for Android.

## Decision
- All previous Bedrock/Wine code, assets, and documentation (if any existed) are considered obsolete.
- The repository is empty at the start of this work; no files need physical deletion.
- This ADR records the cancellation so future contributors do not revive the old plan.
- Repo will be renamed to **Vespera** (short, memorable, unique among Android Java launchers, no Mojang/Minecraft trademark).

## Consequences
- Clean slate for the Java launcher architecture.
- AGENT-A owns engine/native/renderers/drivers/jre.
- AGENT-B owns app/core/ui/docs/CI.
