
# Contributing

Thanks for your interest in contributing! This project is a Qt/OpenCV desktop app with optional camera SDK integrations.

## How to Contribute

1. Fork the repo and create a feature branch: `feature/<short-name>`
2. Keep changes focused and add clear commit messages
3. Update documentation when behavior changes

## Build & Test

```bash
cmake -S . -B build -DQT_ROOT="/Users/dts/Qt/6.2.3/macos"
cmake --build build
```

## Code Style

- Follow [docs/CodingStandards.md](CodingStandards.md)
- Prefer readable, self-contained functions

## Pull Requests

- Describe the problem and the solution
- Include screenshots if UI is changed
- Call out new dependencies or SDK requirements
