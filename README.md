# MiniTCP

An educational transport protocol implemented in C on macOS.

MiniTCP is built from scratch over a utun virtual interface, implementing
reliability mechanisms step by step: sequencing, acknowledgements, retransmission,
flow control, and connection termination.

## Platform

- macOS Apple Silicon (ARM64)
- Apple Clang 17
- C17

## Build

```sh
make
```

## Project structure

```
src/      Protocol implementation
tests/    Unit and malformed-input tests
docs/     Specifications and notes
```
