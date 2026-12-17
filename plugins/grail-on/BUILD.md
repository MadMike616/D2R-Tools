# Building Grail On

Use Windows x64, MSVC C++20 with the Windows SDK, CMake 3.29 or later, Ninja
and Python 3. The tested toolchain is Visual Studio 2026 MSVC 19.51.36260.0,
CMake 4.3.0, Ninja 1.13.2 and Python 3.13.14.

PluginSDK 0.5.0 / ABI 5 is redistributed under third_party/PluginSDK, pinned
by its PIN.json SHA-256 inventory. It corresponds to official revision
8d6bf3633554800f0f870d9ae84fc1935ce223a3. Configuration verifies every header.
There is no network restoration or Git dependency in the normal build.
The source's `.gitattributes` preserves the redistributed SDK bytes on checkout
so Windows line-ending conversion cannot invalidate the pinned hashes.

From an x64 Visual Studio Developer Command Prompt in this source folder:

```
cmake --preset windows-x64-release
cmake --build --preset windows-x64-release
ctest --preset windows-x64-release
cpack --preset windows-x64-release
```

Output is outside source. CMake generates version metadata from VERSION and
the embedded PNG arrays from the retained original images. CMake is the
maintained build and packaging entry point; tools/build.ps1 is a wrapper.
Source exports contain all required SDK, artwork, generator and test inputs.

The saved-bit fixtures are synthetic streams. The optional GRAIL_COMPILED_TABLES
CMake path adds tests using four external grail-on-*.bin table dumps. Those
private game captures are not distributed or required for the normal build.
Grail storage and character saves are never test fixtures or build inputs.

CTest exercises restoration interception, saved bits, read-only recipe queries
and page ownership with SDK doubles. User testing through D2RLoader is still
needed for save/reload and real Grail deposit/withdrawal behavior.
