# Monakai Audio MIDI Utils

![CI](https://github.com/monakai-audio/midi-utils/actions/workflows/ci.yml/badge.svg)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](./LICENSE)

Generic, reusable MIDI utility classes for C++ audio applications. This library
contains no proprietary DSP and is designed to be dropped into JUCE or
non-JUCE projects.

> **Proprietary notice:** DSP algorithms and premium content remain proprietary
> to Monakai Audio. This repository only contains generic MIDI handling code.

## Table of Contents

- [Features](#features)
- [Requirements](#requirements)
- [Installation](#installation)
- [Usage](#usage)
- [Repository structure](#repository-structure)
- [Contributing](#contributing)
- [Security](#security)
- [License](#license)

## Features

- `MidiHandler` — thread-safe callback dispatch for incoming MIDI messages
- `MidiCCMapper` — map MIDI CC numbers to parameter IDs with value ranges
- `MidiNoteProcessor` — note-on/note-off event handling with velocity curves
- Header-only-friendly static library with no external dependencies

## Requirements

- C++17 compiler
- CMake 3.22 or newer (for building the library)

## Installation

```bash
git clone https://github.com/monakai-audio/midi-utils.git
cd midi-utils
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 4
```

## Usage

```cpp
#include <midi-utils/MidiHandler.h>
#include <midi-utils/MidiCCMapper.h>
#include <midi-utils/MidiNoteProcessor.h>

monakai::midi::MidiHandler handler;
handler.addCallback([](const monakai::midi::MidiMessage& msg) {
    // React to raw MIDI data
});

monakai::midi::MidiCCMapper mapper;
mapper.mapCC(1, 0);          // mod wheel -> parameter 0
mapper.mapCC(7, 1, 0.0f, 1.0f); // volume -> parameter 1

monakai::midi::MidiNoteProcessor notes;
notes.setOutputCallback([](const monakai::midi::NoteEvent& ev) {
    // Handle note events
});
notes.processNoteOn(1, 60, 0.8f);
```

## Repository structure

```
midi-utils/
├── include/midi-utils/     # Public headers
├── src/                    # Source files
├── .github/workflows/      # CI verification
├── CMakeLists.txt
├── LICENSE
├── README.md
├── CODE_OF_CONDUCT.md
└── SECURITY.md
```

## Contributing

See [Contributing Guide](../docs/docs/contributing.md) and
[Code of Conduct](./CODE_OF_CONDUCT.md).

## Security

See [SECURITY.md](./SECURITY.md).

## License

This repository is licensed under the [MIT License](./LICENSE).
