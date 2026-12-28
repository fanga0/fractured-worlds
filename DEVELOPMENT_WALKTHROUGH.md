r

# Fractured Worlds development walkthrough

Follow this guide one exercise at a time when you’re ready to begin. You write the game. Codex walks you through the Godot editor and C++ changes, explains why each step is needed, and helps you debug your result. The [game design](GAME_DESIGN.md) describes what we are building. The [C++ project guide](CPP_PROJECT_GUIDE.md) is the reference for code, tooling, and release decisions.

Use Python as the default comparison when explaining a C++ concept. Use JavaScript or TypeScript when either gives a clearer analogy.

## Where things go

The project already has `project.godot` and the KayKit assets in `assets/`. The C++ extension and authored scenes are the first pieces you’ll add. The paths below are destinations for the exercises.

| Path                                | What belongs there                                                                 | When it appears   |
| ----------------------------------- | ---------------------------------------------------------------------------------- | ----------------- |
| `native/src/godot/`               | C++ classes Godot can instantiate and the extension registration code              | First exercise    |
| `native/SConstruct`               | Instructions for compiling and linking the extension                               | First exercise    |
| `native/third_party/godot-cpp/`   | The pinned official C++ bindings                                                   | First exercise    |
| `addons/fractured_worlds_native/` | The manifest Godot reads and the `bin/` folder for the native libraries it loads | First exercise    |
| `game/smoke/`                     | The small Godot scene used to prove the extension works                            | First exercise    |
| `build/`                          | Generated exports for local testing                                                | First Web export  |
| `game/player/`                    | The Warden scene and its authored resources                                        | Movement exercise |

Place a `.gdignore` in `native/` and `build/` when you create those directories so Godot skips their contents during project scanning. Keep the extension manifest and libraries in the addon directory so Godot can find them. [Godot project organization](https://docs.godotengine.org/en/4.8/tutorials/best_practices/project_organization.html) · [Godot extension manifest](https://docs.godotengine.org/en/4.8/engine_details/engine_api/gdextension/gdextension_file.html)

## M0 · Make one C++ method run in Godot

You’ll make a custom Godot label display text produced by code you wrote. That gives you one observable result while you learn what the compiler, linker, and Godot loader each do. Use C++20 for the code you write.

1. **Check the workstation.** Open the project folder in VS Code and use its integrated terminal. Run the version checks below. Godot 4.8 stable and Apple Clang were identified on this Mac. The commands establish what is available in your terminal before choosing any installation steps.

   ```sh
   pwd
   /Applications/Godot.app/Contents/MacOS/Godot --version
   xcode-select -p
   clang++ --version
   python3 --version
   command -v scons
   command -v em++
   ```

   The current directory should be `FracturedWorlds`. If a tool path is missing, bring the output to the coaching session. SCons is needed for the first C++ build and Emscripten’s `em++` is needed for the Web build.
2. **Set up the macOS build.** Add the pinned `godot-cpp` dependency and the small SCons build under `native/` using the official example as a reference. Build for the Mac’s arm64 architecture and select ISO C++20 for the files you write. This is where we’ll go through what a header, source file, and compiled library are. The build is ready for Godot once it produces the library at the path in the extension manifest. [Godot C++ tutorial](https://docs.godotengine.org/en/4.8/tutorials/scripting/cpp/gdextension_cpp_example.html) · [Godot SCons workflow](https://docs.godotengine.org/en/4.8/tutorials/scripting/cpp/build_system/scons.html)
3. **Write the first class.** In `native/src/godot/`, write a `NativeProbe` class derived from Godot’s `Label`. Give it a const method that returns a known string and call the method from the node’s ready callback to set its text. Register the class through the extension entry point. In Godot, create `game/smoke/native_probe.tscn` with your class as the root and run that scene. The text should appear. Change the string and rebuild once to see the result change. This proves the editor is loading your library. [Godot C++ tutorial](https://docs.godotengine.org/en/4.8/tutorials/scripting/cpp/gdextension_cpp_example.html)

   **Check your source before linking.** From the project root, run this once you have saved `native_probe.cpp`. Clang checks the source and the headers it includes. The two `-isystem` paths supply the checked-in and generated Godot bindings.

   ```sh
   clang++ -std=c++20 -Wall -Wextra -Wpedantic -fsyntax-only \
     -isystem native/third_party/godot-cpp/include \
     -isystem native/third_party/godot-cpp/gen/include \
     native/src/godot/native_probe.cpp
   echo $?
   ```

   A quiet compiler run and status `0` mean the file passed this check. For an error, read the first `file:line:column` location and start there. SCons will compile, link, and produce the library once the extension build is set up.
4. **Prove the same class works in Safari.** Build the extension for WebAssembly and point the manifest’s Web entry to it. Export the test scene using the Compatibility renderer and the matching Web template with Extension Support. Serve it over HTTPS with the required cross-origin isolation and open it on your iPhone 15. Seeing the same text proves the browser loaded and ran the extension. Pick the hosting or local HTTPS setup together once the Mac build works. [Godot Web export](https://docs.godotengine.org/en/4.8/tutorials/export/exporting_for_web.html)

At each checkpoint, save the first compiler or Godot error and the command or editor action that produced it. We’ll trace the cause together before adding the next piece. The next exercise is the Warden movement room, starting with a floor, one obstacle, and a C++ controller.
