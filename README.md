<div align="center">

# icarus ☀️

### Custom 64-bit x86 Kernel

</div>

Icarus is a hobby kernel developed from scratch. We started this project for fun and curiosity to learn more about what happens under the hood.

## Prerequisites

- [x86_64-elf cross-compiler](https://wiki.osdev.org/GCC_Cross-Compiler)
- CMake
- Ninja
- xorriso
- GRUB
- QEMU

## Build and Run

### Non-Nix Users

```sh
cmake -B build
cmake --build build --target iso
qemu-system-i386 -cdrom build/icarus.iso
```

### Nix Users

```sh
nix build
nix run
```

#### Develop on Nix

Enter the Nix shell with all toolchains and dependencies:

```sh
nix develop
```

Optionally, automate loading the environment with `direnv` and `nix-direnv`:

```sh
echo "use flake" > .envrc
direnv allow
```

## References

- [OSDev Wiki](https://wiki.osdev.org/Expanded_Main_Page)
- [Operating Systems: Three Easy Pieces](https://pages.cs.wisc.edu/~remzi/OSTEP/)
