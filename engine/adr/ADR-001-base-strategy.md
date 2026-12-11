# ADR-001: Base strategy
Status: Accepted for clean native implementation; provenance audit open.

The current repository slug is not product scope. Product scope is exclusively a Minecraft Java Edition launcher for Android. The audited main branch contained only README.md; B's feature branch contains the Java launcher scaffold. No Bedrock/Wine implementation was present in the audited main tree. Build the native engine cleanly; do not copy launcher or native code until exact upstream revision, license, attribution and compatibility obligations are verified. Root project license and full branch history remain verification blockers.
