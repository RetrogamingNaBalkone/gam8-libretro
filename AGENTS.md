# Gam8 project organization

- Write all project documentation in English: README files, docs, agent instructions, code comments and commit messages.
- A document without a language suffix is in English. A translation, or a document in another language, carries the language code before the extension, for example `README.ru.md`.

- Run `python tools/build_release.py` every time the core is rebuilt. The script builds Windows x86 and x64; Linux x86, x64, ARMv6 hard-float, ARMv7 hard-float and ARM64; and Android armeabi-v7a, arm64-v8a, x86 and x86_64. Use the shared Zig and Android NDK installations outside the repository.
- `build/` is the working directory for builds and tests. It holds object files, build-system configuration, temporary downloads, unpacked dependencies, test copies of ROMs and BIOS, dumps and logs.
- `dist/<platform>/` holds finished files ready for installation or handoff. Keep different architectures and configurations in separate directories when their file names match. Include the core metadata and licenses in each package.
- For a one-off run, create a dedicated temporary subdirectory in `build/`. Remove it on success, on failure and on normal interruption. Print the cause of a failure before deleting the diagnostics. Publish finished files only after a successful build.
- For repeated manual builds, an explicitly chosen working directory in `build/` may be kept. Delete it when the work is finished. The script deletes only the temporary data it created. Input archives, user-installed SDKs and results of other runs belong to the user.
- Use installed tools and external source collections directly. If you downloaded an archive specifically for a task, delete the archive, its parts and any temporarily unpacked files when the work is done.
- Before handing off, check the contents of the repository root, `build/`, `dist/` and the Git working tree. Keep both output directories out of Git.
