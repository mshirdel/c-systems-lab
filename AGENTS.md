# Repository Guidelines

## Project Structure & Module Organization

This repository contains small C systems programming exercises at the root. `ping.c` implements a basic ICMP echo request, `sandbox.c` is a small experiment, and `docs/checksum-study-notes.md` documents checksum concepts. The checked-in `ping` and `sandbox` files are compiled binaries; rebuild them from their corresponding `.c` sources. `docs/` is available for supporting material. Keep new exercises focused and use descriptive filenames.

## Build, Test, and Development Commands

Build with a C compiler and warnings enabled:

```sh
cc -std=c11 -Wall -Wextra -Wpedantic -o ping ping.c
cc -std=c11 -Wall -Wextra -Wpedantic -o sandbox sandbox.c
```

Run `./sandbox` for the local experiment. Run `./ping <IPv4-address>` to send one ICMP request; raw sockets may require elevated privileges or a suitable capability. There is no configured build system or test suite yet. For changes, compile the affected source and exercise its relevant behavior manually.

## Coding Style & Naming Conventions

Use C with two-space indentation, braces on the same line as declarations or control statements, and descriptive `snake_case` names for functions and variables. Keep helpers `static` when they are only used within one source file. Include the standard or system header that declares each API, check system-call return values, and report failures with `perror` where appropriate. Preserve the small, standalone nature of the exercises.

## Testing Guidelines

No automated testing framework or coverage requirement is configured. Compile with the warning flags above after each change. For `ping.c`, check argument validation with no argument and an invalid IPv4 address before testing against a reachable target. Do not assume network access or raw-socket privileges are available in every environment.

## Commit & Pull Request Guidelines

The available history has one initial commit (`Add initial C systems programming materials`), which does not establish a detailed convention. Use a short imperative subject that describes the change, such as `Handle odd-length checksum input`. Pull requests should explain the behavior changed, note how it was compiled or checked, and include sample output when it clarifies a change. Link related issues when applicable.

## Security & Configuration Tips

`ping.c` opens a raw socket. Grant only the permissions needed to run it, and avoid running unrelated development commands as root. Do not commit credentials, machine-specific configuration, or generated artifacts unless they are part of the exercise.
