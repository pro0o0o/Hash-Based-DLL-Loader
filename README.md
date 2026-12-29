# Hash-Based DLL Loader

A Windows Native API project demonstrating hash-based DLL discovery, dynamic module loading, and runtime API resolution.

## Overview

This project is a Proof of Concept (PoC) that explores an alternative approach to locating and loading DLLs using hash-based filename matching rather than explicitly referencing DLL names.

It uses Windows Native APIs to enumerate DLL files, identify a target module through its filename hash, load the selected library, and dynamically resolve an exported function.

The project was developed as a practical experiment with Windows Internals and dynamic module resolution.

## Features

- **Hash-Based DLL Discovery:** Identifies DLL files by comparing their filename hashes.
- **Native Directory Enumeration:** Uses `NtOpenFile` and `NtQueryDirectoryFile` to enumerate DLL files.
- **Dynamic DLL Loading:** Uses `LdrLoadDll` to load the matching module.
- **Runtime API Resolution:** Uses `LdrGetProcedureAddress` to resolve exported functions.
- **PEB Module Enumeration:** Includes a routine for inspecting modules already loaded in the current process.

## Technologies

- C / C++
- Windows Native API
- PHNT headers
- Windows Loader APIs
- Process Environment Block (PEB)
- DLL Export Resolution

## How It Works

The main implementation follows this workflow:

1. Opens the Windows System32 directory.
2. Enumerates DLL files through `NtQueryDirectoryFile`.
3. Calculates a hash for each DLL filename.
4. Compares each calculated hash against the requested hash.
5. Loads the matching DLL using `LdrLoadDll`.
6. Resolves an exported function using `LdrGetProcedureAddress`.
7. Invokes the resolved function.
8. Releases the module reference using `LdrUnloadDll`.

A separate routine also explores enumerating already-loaded modules through the PEB loader data structures.

## Native APIs

| API | Purpose |
|---|---|
| `NtOpenFile` | Opens the target directory |
| `NtQueryDirectoryFile` | Enumerates directory entries |
| `LdrLoadDll` | Loads a DLL |
| `LdrGetProcedureAddress` | Resolves an exported function |
| `LdrUnloadDll` | Releases a module reference |
| `RtlUpcaseUnicodeString` | Converts module names to uppercase for hashing |

## Demonstration

The included demonstration attempts to:

- Locate a DLL using its filename hash.
- Load the matching module.
- Resolve `MessageBoxW` dynamically.
- Invoke the resolved function.

This demonstrates the use of hash-based module discovery alongside runtime API resolution.

## Static Analysis Considerations

Hash-based module discovery and dynamic API resolution change how DLL and API references appear in a compiled binary.

Unlike conventional approaches that explicitly reference module and function names, this implementation uses hash values for module discovery and resolves the requested export at runtime.

However, this does not guarantee undetectability. The underlying behavior can still be examined through code analysis, execution behavior, and other detection techniques.

## Limitations

- This implementation is a Proof of Concept, not a production-ready loader.
- Hash collisions are possible.
- Directory enumeration and string handling have limited validation.
- Error handling and resource cleanup are not comprehensive.
- Native API behavior and internal structures may vary between Windows versions.
- Successful module loading does not guarantee that every exported function is available or compatible.

## Disclaimer

This project was developed for educational purposes and controlled experimentation with Windows Internals and Native APIs.

It demonstrates DLL discovery, dynamic module loading, and runtime API resolution. It does not guarantee stealth or bypass of security products.

## License

See the [LICENSE](LICENSE) file.
