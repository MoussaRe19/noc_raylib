# noc_raylib

Implementations of concepts from Daniel Shiffman's *[The Nature of Code](https://natureofcode.com/)*, written in C99 using [Raylib](https://www.raylib.com/).

## Requirements

* C99 compiler (`gcc` or `clang`)
* `make`
* `raylib` (development libraries)
* Linux environment

## Usage

```bash
# Build and run the default main.c
make run

# Run a specific example from the examples/ folder
make run TARGET=wander

# Clean build artifacts
make clean

```

> **Note:** Run `make clean` before switching targets to prevent binary collision.

## License

Unlicense / Public Domain.
