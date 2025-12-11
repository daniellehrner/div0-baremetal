# div0-baremetal

Minimal standalone example using the div0 EVM library in bare-metal mode.

## Dependencies

### Linux (Ubuntu/Debian)
```bash
sudo apt install build-essential cmake clang libc++-dev libc++abi-dev ccache
```

### macOS
```bash
brew install cmake ccache
```

## Build

| Command | Description |
|---------|-------------|
| `make` | Build the project |
| `make run` | Build and run |
| `make clean` | Remove build directory |
| `make rebuild` | Clean and rebuild |
| `make configure` | Run CMake configuration only |

Set build type: `make BUILD_TYPE=Release`