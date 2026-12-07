# Polymer → LeviLauncher Android port plan

## 1. What is being ported

Polymer provides a Java/Fabric server-side API for custom blocks, items, entities, registry handling, and resource-pack delivery. It also has a small client utility layer.

LeviLauncher Android is a Bedrock Edition launcher. It loads Android-native shared libraries through PreLoader; it does not load Fabric mods or Java `.jar` files.

Therefore this is a feature reimplementation against Bedrock internals, not a source-compatible Fabric port.

## 2. Runtime constraints

- Target ABI: `arm64-v8a`.
- Language: C++20.
- Loader: `LiteLDev/preloader-android`.
- Distribution target: LeviLauncher-compatible native mod package (`.levipack`).
- Target game version: keep version-specific offsets and layouts isolated; do not hard-code unverified addresses.
- The current scaffold deliberately avoids calling undocumented game functions.

## 3. Feature mapping

| Polymer concept | Bedrock-side implementation direction | Status |
|---|---|---|
| Polymer core / lifecycle | PreLoader native lifecycle | Scaffold |
| Custom item representation | Investigate Bedrock item registry and network-safe client representation | Research |
| Custom block representation | Investigate block palette/registry and resource-pack mapping | Research |
| Custom entities | Investigate entity definitions, render assets, and spawn/network behavior | Research |
| Resource pack integration | Bedrock resource-pack metadata/assets and local pack lifecycle | Planned |
| Registry synchronization | Bedrock-specific registry/network compatibility layer | Research |
| Server-side authoritative content | Requires compatible server implementation; client-only Android mod cannot provide it | Not a client feature |
| Client utility/QOL features | Native client hooks where stable and permitted | Planned |

## 4. Architecture

```
PreLoader
  └── PsychicMemoryMod (native lifecycle)
        ├── VersionProfile
        ├── ResourcePackManager
        ├── ContentRegistry (abstract IDs and definitions)
        ├── BedrockAdapter (version-specific integration)
        └── Diagnostics
```

Keep the portable data model separate from Bedrock-specific hooks. Every hook must be gated by a verified game-version profile and fail closed if its signature or expected layout is unavailable.

## 5. Milestones

1. **Bootstrap:** load the `.so`, register lifecycle, write a clear startup log.
2. **Runtime discovery:** verify game version, ABI, PreLoader lifecycle, and safe game-thread callbacks.
3. **Resource packs:** validate, stage, and activate a minimal local resource pack without changing gameplay registries.
4. **Content metadata:** define stable namespaced IDs and validated JSON definitions.
5. **First content prototype:** choose one supported content type and test in a local world.
6. **Networking and multiplayer:** only after documenting Bedrock protocol behavior and server authority boundaries.
7. **Packaging:** produce and test a `.levipack` for the exact target game version.

## 6. Safety and compatibility rules

- No guessed offsets, signatures, vtables, or structure layouts.
- No global hooks until the target version is identified and validated.
- Do not claim a custom item/block/entity exists server-side merely because the client renders a local substitute.
- Keep all test content in a disposable local world.
- Log unsupported versions and disable the affected feature rather than crashing.
- Preserve upstream attribution and LGPL-3.0 notices if Polymer code is ever copied or adapted.
