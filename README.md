\# Battle for Wesnoth — DLL Injection \& Code Cave Lab



Educational reverse engineering and Windows internals lab demonstrating basic DLL injection and code cave hooking on the open-source game \[Battle for Wesnoth](https://www.wesnoth.org/) (\*\*v1.14.9\*\*).



\## Overview

This repository collects the C++ source files developed during local experiments in VS Code, paired with a generic DLL injector used to load each test module into the target process.



\## Source Files

\* \*\*DLL Injector (Universal Loader):\*\* Generic injector used to load all four DLLs below into \*Battle for Wesnoth\* (v1.14.9).

\* \*\*`Change\_Gold\_pressing\_M\_on\_keyboard.cpp`:\*\* Test DLL that modifies gold when pressing the `M` key, demonstrating input-triggered state changes.

\* \*\*`Change2ndPlayerGold.cpp`:\*\* Test DLL targeting a secondary player's gold value, illustrating multi-entity memory offsets/pointers.

\* \*\*`CodeCave\_for\_printing\_gold.cpp`:\*\* Experiment combining DLL/code injection with a code cave routine to read/print gold values.

\* \*\*`Simple\_Program\_for\_change\_gold.cpp`:\*\* Minimal program to modify user gold. This is not a DLL.



\## Workflow \& Setup

\* \*\*Target:\*\* Battle for Wesnoth v1.14.9 (open-source, local testing only)

\* \*\*IDE / Tooling:\*\* Visual Studio + C++ compiler (matching target architecture)

\* \*\*Repository Policy:\*\* Source code (`.cpp`) only — compiled binaries (`.exe`, `.dll`) are excluded.



\## Build \& Usage Notes

1\. Open the relevant `.cpp` file in Visual Studio and compile it matching the target process architecture.

2\. Start \*Battle for Wesnoth\* (v1.14.9) in a local test environment.

3\. Run the compiled injector against the target process and load the desired DLL.



\## Limitations \& Disclaimer

\* Memory addresses and offsets are tied to \*\*Battle for Wesnoth v1.14.9\*\* and may break across builds or compiler configurations.

\* Created strictly for educational study of DLL injection, memory layout, and control-flow concepts on open-source software, with the goal of understanding how to defend against this kind of attack.

