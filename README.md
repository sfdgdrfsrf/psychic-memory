# Polymer for LeviLauncher Android (working title: Psychic Memory)

An independent Bedrock Edition reimplementation of selected ideas from [Polymer](https://github.com/Patbox/polymer), targeting LeviLauncher Android and its PreLoader native-mod runtime.

> **Status: early port scaffold.** This repository is not yet a working Polymer replacement. The first commit establishes the native-mod entry point and documents the compatibility boundary.

## Important platform distinction

Polymer is a **Minecraft Java Edition / Fabric** library. LeviLauncher Android launches **Minecraft Bedrock Edition** and loads Android-native `.so` mods through PreLoader. A Fabric `.jar` cannot be loaded by LeviLauncher, and Polymer's Java classes, mixins, registries, and Fabric APIs cannot be reused as a drop-in Android mod.

This project therefore targets a **native C++20 Bedrock reimplementation**, not a Java-to-Android binary conversion.

## Intended direction

- Android `arm64-v8a` native library.
- PreLoader Android lifecycle and mod manifest.
- C++20 core with small, version-aware Bedrock adapters.
- Resource-pack and custom-content foundations first.
- Investigate safe client-side registry, item, block, and entity presentation support.
- Keep server-authoritative behavior on the server; do not pretend a client-only mod can create authoritative server content.

## Build status

The repository currently contains a lifecycle scaffold and design notes. A distributable `.levipack` and feature-complete mod will be added only after the runtime integration and target Bedrock version are verified.

## Upstream

- Polymer: https://github.com/Patbox/polymer
- PreLoader Android: https://github.com/LiteLDev/preloader-android
- LeviLauncher Android: https://github.com/LiteLDev/LeviLauncher-Android
- LeviLamina: https://github.com/LiteLDev/LeviLamina

Polymer is licensed under LGPL-3.0. This repository is an independent reimplementation scaffold; no Polymer source files have been copied into this initial commit. Any future code copied or adapted from Polymer must retain its license notices and comply with LGPL-3.0.

## License

No project-wide license is declared yet. See the upstream licensing note above before redistributing derivative code.
