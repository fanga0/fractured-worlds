# Modern C++ project guide for Fractured Worlds

**Status** · Engineering plan for discussion. One developer writes the game in C++ with coaching. The first shared demo must run from a free browser link. Native iOS remains the first app target. C++20 is the recommended starting dialect. The working gameplay scope is in the [game design](GAME_DESIGN.md).

The development machine is an M1 MacBook Pro with Godot 4.8 stable, Xcode, and Apple Clang. The iPhone 15 on iOS 27.3 is the first device. The iPad mini is reported to be on the same OS version, with its exact generation still to be confirmed. The Xiaomi Mi 10T is available for later Android evaluation. Signing, browser exports, and device builds have yet to be verified. [Godot release archive](https://godotengine.org/download/archive/)

## Gameplay in C++ with Godot

**Write gameplay in C++ using Godot’s official GDExtension bindings.** Start with a small C++ `CharacterBody3D` controller for the Warden. As the game grows, use C++ for combat timing, ability rules, and the World Echo state. Build scenes, camera, collision, animation, input actions, and the touch HUD with Godot’s existing tools. Typed GDScript is optional for small presentation tasks such as showing a hint or wiring a screen. Keep each gameplay rule in one place. [Godot scripting languages](https://docs.godotengine.org/en/4.8/getting_started/step_by_step/scripting_languages.html) · [Godot C++ GDExtension guide](https://docs.godotengine.org/en/4.8/tutorials/scripting/cpp/gdextension_cpp_example.html)

Add a standalone rule when it has a clear job and a testable input and output. Shield Bash is an example. C++ decides whether the target is still in its interrupt window. Godot detects contact and presents the result. Start with simple composition and keep one build definition. A C++ gameplay project still gets its rendering, physics, and editor workflow from Godot. [Godot CPU optimization](https://docs.godotengine.org/en/4.8/tutorials/performance/cpu_optimization.html)

### How we’ll learn while building

Follow the [development walkthrough](DEVELOPMENT_WALKTHROUGH.md) for each exercise. Codex explains the goal, which file or Godot panel to work in, the concept being practiced, the trade-offs behind the recommendation, and how to check the result. The developer writes the code. When something fails, start with the compiler or Godot error, reproduce it locally, and use a hint or a small example to understand the cause. Codex reviews the change and edits code when asked.

| First assignments, once authorized | What to learn | How to know it works |
| --- | --- | --- |
| Register one tiny C++ type and call one method from a minimal scene | Source files and headers, compile vs link vs load, and the Godot boundary | The scene calls the method on macOS and in mobile Safari. Repeat in a signed iPhone build once Personal Team signing is set up. |
| Write the Warden movement controller | Value types, functions, references, input actions, and physics updates | The Warden moves from keyboard and touch, stops when released, and collides with an obstacle. |
| Implement one combat rule and a few focused checks | Scoped enums, `const`, time units, state transitions, and debugging with LLDB | Shield Bash interrupts inside the allowed window and fails at the documented boundary. Repeated contact applies one hit per attack. |

## C++ baseline and portability

- **Use ISO C++20 for our code.** It gives us `std::span`, concepts, and ranges, alongside the ownership and value semantics we’ll practice every day. Use new features where they simplify a specific task. Keep ordinary self-contained headers. Adopt C++23 later if there is a concrete benefit and the pinned macOS, iOS, and Emscripten builds all pass. Verify the C++ library features we use against the actual deployment targets. [Apple C++ support](https://developer.apple.com/xcode/cpp/) · [Clang language status](https://clang.llvm.org/cxx_status.html)
- **Expect to read C++17 in other projects.** In JetBrains’ 2025 survey of about 1,800 C++ developers, 43% reported regularly using C++17, 34% C++20, and 21% C++23. Respondents could report multiple standards. These figures describe the survey sample across fields. [JetBrains State of C++ 2025](https://lp.jetbrains.com/the-state-of-cpp-2025/)
- **Practice habits that carry over to automotive software.** Own lifetimes explicitly, give units a type, validate inputs, test state boundaries, and verify builds with static analysis and reproducible checks. MISRA C++:2023 targets C++17 in critical systems. AUTOSAR Adaptive R26-11 specifies C++17 as the minimum for its platform codebase. A particular team’s language subset, verification evidence, and functional safety process are additional skills to learn on that project. [MISRA C++:2023](https://misra.org.uk/product/misra-cpp2023/) · [AUTOSAR Adaptive R26-11, section 1.5.2](https://www.autosar.org/fileadmin/standards/R26-11/AP/AUTOSAR_AP_TR_ReleaseOverview.pdf#page=13) · [ISO 26262 software development](https://www.iso.org/standard/68388.html)
- Pin Godot and matching export templates, the exact `godot-cpp` revision and API, and the Xcode, Emscripten, and SCons versions used for builds. The candidate is `godot-cpp` `10.0.1-stable` with `api_version=4.8`. The bindings default to C++17. Set ISO C++20 on our targets and verify it in the actual compiler commands. Preserve versions and license notices for shipped dependencies. [godot-cpp release](https://github.com/godotengine/godot-cpp/releases/tag/10.0.1-stable) · [API selection](https://github.com/godotengine/godot-cpp/blob/10.0.1-stable/tools/godotcpp.py) · [Compiler flags](https://github.com/godotengine/godot-cpp/blob/10.0.1-stable/tools/common_compiler_flags.py)

## Rules for first-party C++

The following project rules apply to code we write. Generated bindings, vendor code, and engine-facing code use the conventions their APIs require. [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines)

| Area | Do | Avoid |
| --- | --- | --- |
| Ownership and cleanup | Store values directly by default. Put resources in RAII types. Use `std::unique_ptr` for deliberate heap ownership and `std::shared_ptr` only when independent owners truly share a lifetime. Prefer the Rule of Zero and factories such as `std::make_unique`. | Owning raw pointers, explicit `new` and `delete`, `malloc` and `free` in first-party gameplay, reference cycles, and hand-written cleanup on every error path. |
| Parameters and views | Pass small values by value and larger read-only objects by `const&` where appropriate. Use `std::span` or `std::string_view` for a bounded borrow and an owning type when data must survive a call. Use a raw pointer to express an optional borrow when appropriate. Document borrowing requirements for stored views and callbacks. | Returning a view into a temporary, retaining pointers or spans after their owner dies or reallocates, capturing a local by reference in a delayed callback, and moving a local just to return it. |
| Types and invariants | Initialize every field. Use `enum class` for gameplay states, `std::chrono` for durations inside native rules, named units at engine conversions, and validated construction for values that must satisfy an invariant. Use explicit checked conversions for narrowing, signedness changes, and float-to-integer boundaries. | Magic numbers, integer state flags, mixing seconds with milliseconds, assuming unsigned arithmetic makes indexing safe, C-style casts, `NULL`, and macros for constants or ordinary functions. |
| Data and algorithms | Use `std::array` for fixed-size collections and `std::vector` as the usual variable-sized sequence. Prefer a simple loop or a standard algorithm that expresses intent. Include the headers you use and keep dependencies private when possible. | Owning C arrays and string buffers, depending on transitive includes, blanket `using namespace` directives in headers, hand-written buffer operations, universal utility headers, and elaborate templates for a single caller. |
| Errors | Use `std::optional` for expected absence, such as no target in range. Use a scoped enum or a small feature-specific result type when callers need a reason. Validate external data before mutation and surface an actionable error. Use assertions for internal invariants. | Unchecked dereferences, sentinel values for unrelated error states, relying on assertions for save validation, silently swallowing errors, recreating a generic `std::expected` for C++20, or marking code `noexcept` without checking its calls. |
| Design | Prefer composition and feature-sized interfaces. Make timing or randomness explicit in rules that need them. Place public types in a project namespace and use `override` for overrides. Keep mutable state owned by the feature that updates it. | Global mutable state, deep inheritance, a generic event bus, a custom ECS, and abstractions introduced purely for possible future multiplayer. |

### Godot integration and lifetime

- Keep `native/src/gameplay/` independent of Godot headers and types where practical. Expose a small API through `native/src/godot/`. Translate Godot strings, containers, engine time units, and failures at the boundary. Use Godot types in bound signatures and handle any native exceptions before returning control to Godot. The candidate bindings disable exceptions by default. Record the exception and RTTI settings for first-party targets explicitly. [godot-cpp build options](https://github.com/godotengine/godot-cpp/blob/10.0.1-stable/tools/godotcpp.py)
- Scene-tree parenting governs child lifetimes. Use `queue_free()` for normal node teardown and documented Godot allocation and cleanup APIs for engine-owned types. Scene-tree parenting and Godot’s separate scene-serialization `owner` property have different roles. A raw node pointer is a borrow. For references that must outlive a frame or scene transition, store an engine object ID where appropriate and re-resolve it before use. Keep `RefCounted` objects such as Resources in Godot’s `Ref<T>`. Keep STL smart pointers for native-owned objects. [Godot Node](https://docs.godotengine.org/en/4.8/classes/class_node.html) · [Godot RefCounted](https://docs.godotengine.org/en/4.8/classes/class_refcounted.html) · [Godot allocation conventions](https://docs.godotengine.org/en/4.8/engine_details/architecture/core_types.html)
- Keep the active scene tree on the main thread. Start with single-threaded gameplay. If profiling justifies offloading work, hand workers owned data or immutable snapshots, use scoped thread ownership and cancellation, and publish results safely to the main thread. Avoid detached threads and capture-by-reference into asynchronous work. [Godot thread-safe APIs](https://docs.godotengine.org/en/4.8/tutorials/performance/thread_safe_apis.html)

### Common game bugs to catch in review

- **Duplicate combat hits.** Tie hit application to one explicit attack window and track which targets were hit by that attack. Test that a target overlapping for several physics ticks takes one hit and that an interrupt closes the window.
- **Timing tied to display frames.** Use physics ticks for physics-facing updates and explicit elapsed time or tick counts for gameplay. Test cooldown boundaries and behavior through pause and resume.
- **Tuning leaks between instances.** Keep authored skill and enemy Resources as definitions and store runtime cooldown, health, and quest state per instance or save. Keep tunable values in the editor.
- **Fragile saves.** Persist stable IDs and a schema version in `user://`. Validate before replacing in-memory state, keep a recoverable previous save, and test missing, truncated, old, and unsupported future data. Avoid serializing raw structs, pointers, transient node paths, or enum ordinals as a long-lived save format.
- **Optimizing the wrong work.** Measure frame times, memory, and heat in a release-like build on the phones. Profile before adding pools, allocators, threading, or native ports. Include rendering and asset costs when reviewing a slow frame.

## Suggested folder structure

There is no single industry-wide tree for C++. This layout follows familiar source, test, dependency, and output conventions while keeping each Godot feature’s scene, script, and authored resources close together. It keeps the current root `project.godot` and existing `assets/` paths. Add directories when the first file needs them. [Godot project organization](https://docs.godotengine.org/en/4.8/tutorials/best_practices/project_organization.html)

```text
FracturedWorlds/
├── project.godot
├── GAME_DESIGN.md
├── CPP_PROJECT_GUIDE.md
├── DEVELOPMENT_WALKTHROUGH.md
├── assets/                         # Imported asset packs and their licenses
├── game/
│   ├── smoke/                      # Small scene for extension checks
│   ├── player/                     # Player scene and tuning resources
│   ├── combat/
│   ├── world/
│   └── ui/
├── addons/fractured_worlds_native/
│   ├── fractured_worlds.gdextension
│   └── bin/                        # Staged native binaries for Godot
├── native/
│   ├── .gdignore                    # Exclude native sources and dependencies from Godot scanning
│   ├── SConstruct
│   ├── src/
│   │   ├── gameplay/                # Engine-independent C++ rules
│   │   └── godot/                   # Bindings, adapters, and extension registration
│   ├── tests/                      # Host-side C++ tests
│   └── third_party/godot-cpp/       # Pinned bindings
└── build/                          # Native intermediates and exported packages
    └── .gdignore                    # Exclude build output from Godot scanning
```

Keep Godot test scenes beside their feature or in a root `tests/` if several features share a harness. Use `snake_case` filenames and keep private C++ headers beside their implementation. Introduce an `include/` tree when a library has a public interface consumed by multiple targets. Track authored scenes and Resources, their committed UID/import sidecars where needed, and non-secret export presets. Exclude cache, compiled artifacts, local SDK paths, and signing material from version control. Use Git LFS for large source assets if repository hosting and asset sizes warrant it. [Godot version control guidance](https://docs.godotengine.org/en/4.8/tutorials/best_practices/version_control_systems.html)

## Recommended tools when native development starts

| Tool | Why use it here |
| --- | --- |
| Godot 4.8 editor plus matching export templates | Author and tune scenes with the same engine version used for device exports. Use the built-in profiler and headless command line for different checks. [Godot command line](https://docs.godotengine.org/en/4.8/tutorials/editor/command_line_tutorial.html) |
| SCons with the official `godot-cpp` template as reference | Primary upstream build path for GDExtension with platform configurations and a generated `compile_commands.json`. CMake and Ninja can be a later learning exercise. Maintain one build definition for the game. [SCons documentation](https://docs.godotengine.org/en/4.8/tutorials/scripting/cpp/build_system/scons.html) · [CMake documentation](https://docs.godotengine.org/en/4.8/tutorials/scripting/cpp/build_system/cmake.html) · [Official template](https://github.com/godotengine/godot-cpp-template) |
| Xcode, Apple Clang, LLDB, and Instruments | Native macOS and iOS/iPadOS compilation, device signing and debugging, and on-device time and memory profiling. [Xcode C++ support](https://developer.apple.com/xcode/cpp/) · [Instruments](https://developer.apple.com/tutorials/instruments) |
| Emscripten and Safari Web Inspector | Compile the C++ extension to WebAssembly and debug the actual mobile browser build. Use an extension-enabled Godot Web template and check the pinned Emscripten build against it. [Godot Web exports](https://docs.godotengine.org/en/4.8/tutorials/export/exporting_for_web.html) · [godot-cpp Web build options](https://github.com/godotengine/godot-cpp/blob/10.0.1-stable/tools/web.py) |
| Android SDK and NDK Clang/libc++ with `adb`, if Android enters scope | Cross-compile the Android extension, install APKs, and collect device logs. [Godot Android export](https://docs.godotengine.org/en/4.8/tutorials/export/exporting_for_android.html) · [Android NDK C++ support](https://developer.android.com/ndk/guides/cpp-support) |
| VS Code with clangd, clang-format, and clang-tidy | Use real compiler flags for editor diagnostics, one format configuration, and a focused set of bug-prone, performance, and modernization checks for first-party code. Apply automated fixes after review. [clangd compile commands](https://clangd.llvm.org/design/compile-commands) · [clang-format](https://clang.llvm.org/docs/ClangFormat.html) · [clang-tidy](https://clang.llvm.org/extra/clang-tidy/) |
| Compiler warnings and sanitizers | Start with `-Wall -Wextra -Wpedantic` on first-party targets. Fix findings and gate clean first-party builds in CI. Run AddressSanitizer and UndefinedBehaviorSanitizer on the native host tests. Add a separate ThreadSanitizer run if worker threads are introduced. [ASan](https://clang.llvm.org/docs/AddressSanitizer.html) · [UBSan](https://clang.llvm.org/docs/UndefinedBehaviorSanitizer.html) · [TSan](https://clang.llvm.org/docs/ThreadSanitizer.html) |
| Host-side unit tests and Godot smoke tests | Run native rule tests independently of Godot. A small test executable is sufficient initially. Adopt one pinned framework such as GoogleTest when fixtures or reporting justify it. Use headless Godot for import, extension registration and scene smoke tests. [GoogleTest primer](https://google.github.io/googletest/primer.html) · [Godot command line](https://docs.godotengine.org/en/4.8/tutorials/editor/command_line_tutorial.html) |

## Browser playtest and native Apple workflow

1. **Test a tiny C++ Web export before authoring the forest.** Start with Godot’s Compatibility renderer, which Web exports require for WebGL 2.0. Compile the same extension for macOS and WebAssembly. Select the Godot 4.8 Web with Extensions Single-Threaded template, match its threading setting in the extension build, and serve the export over HTTPS with cross-origin isolation. Confirm that a method really runs on iPhone and iPad Safari. Also check touch, browser viewport sizing, and audio after the first interaction. [Godot Web exports](https://docs.godotengine.org/en/4.8/tutorials/export/exporting_for_web.html) · [Godot 4.8 template variants](https://github.com/godotengine/godot/blob/4.8-stable/editor/export/export_template_manager.cpp)
2. **Share the first playable build as a direct HTTPS link.** Check the sizes of the exported engine and game files before picking a free static host. Cloudflare Pages supports custom headers and has a 25 MiB limit per file. Set `Cross-Origin-Opener-Policy: same-origin` and `Cross-Origin-Embedder-Policy: require-corp` on a host with header control. Godot’s PWA service worker offers another way to provide cross-origin isolation on a host without header control. Test that path on Safari if used. Open the link in a fresh browser session to verify that a tester can start without signing in. Check initial load time on a phone before sharing a larger 3D build. [Godot Web hosting requirements](https://docs.godotengine.org/en/4.8/tutorials/export/exporting_for_web.html#serving-the-files) · [Cloudflare Pages headers](https://developers.cloudflare.com/pages/configuration/headers/) · [Cloudflare Pages limits](https://developers.cloudflare.com/pages/platform/limits/)
3. **Validate native iOS on the iPhone 15, then the iPad mini.** Use matching Godot templates, set a unique bundle ID and team ID, export the Xcode project, and run the signed build on the connected device. A free Apple Account signed in to Xcode enables a Personal Team for your own devices. Personal Team provisioning profiles expire after seven days, so expect to rebuild and reinstall. TestFlight and App Store distribution require an Apple Developer Program membership. Keep the App Store path deferred while the budget is zero. [Godot iOS export](https://docs.godotengine.org/en/4.8/tutorials/export/exporting_for_ios.html) · [Apple developer account options](https://developer.apple.com/help/account/basics/about-your-developer-account) · [Apple membership](https://developer.apple.com/programs/whats-included/)
4. **Prove native packaging with the first feature.** Map macOS, iOS arm64, and WebAssembly builds in the extension manifest and call a method with a known result in each selected export. The Godot 4.8 exporter can package the device dynamic library into an Xcode framework. The optional iOS Simulator supports Compatibility only. Give it a distinct SDK slice if we add Simulator builds. Use physical devices for touch, frame pacing, memory, and heat, and confirm the exported app supports both iPhone and iPad. [Official GDExtension template](https://github.com/godotengine/godot-cpp-template/blob/main/project/bin/example.gdextension) · [Godot Apple exporter](https://github.com/godotengine/godot/blob/4.8-stable/editor/export/editor_export_platform_apple_embedded.cpp#L1064) · [Godot iOS export](https://docs.godotengine.org/en/4.8/tutorials/export/exporting_for_ios.html)

Android is a later decision. If we choose it, validate the first APK on the Xiaomi Mi 10T and match the NDK and every enabled ABI to the pinned extension build. Before any Google Play release, validate the signed AAB and applicable 16 KB alignment for its native libraries and resulting APKs. [Godot Android export](https://docs.godotengine.org/en/4.8/tutorials/export/exporting_for_android.html) · [Android 16 KB guidance](https://developer.android.com/guide/practices/page-sizes)

| Gate | Evidence |
| --- | --- |
| Build proof | Clean builds from pinned inputs, successful C++ calls on the Mac and in mobile Safari, and the native call on the iPhone after signing is configured. |
| Playable slice | A tester opens the link without signing in and can play through on a supported phone browser. Check touch, viewport, orientation, and resume. For the native build, check a full offline playthrough, safe areas on both Apple devices, and save/reload where implemented. Log the device, OS, renderer, build version, and frame-time and memory observations. Measure the draft 30 FPS target on the reference hardware. |
| Release candidate | Smoke-test each selected release artifact. Keep versioned symbols with native builds and signing material outside version control. Verify asset licenses, save migration, and applicable hosting or store requirements. |

Use repeatable local builds first. Add clean-checkout CI when it will save time, keeping the build runnable from the Mac without a paid service. Preserve the build inputs and versioned artifacts so a shared build can be rebuilt and diagnosed.
