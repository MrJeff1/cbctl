# cbctl

**cbctl** is a lightweight command-line utility for interacting with your system clipboard.
It allows copying text, piping input, managing clipboard history, encoding files, and monitoring clipboard changes directly from the terminal.

## Features

- Copy text to the clipboard
- Copy piped input
- Paste clipboard contents
- Copy files to clipboard
- Base64 encode files before copying
- Clipboard history
- Interactive history selection
- Clipboard change watcher
- Works with common clipboard tools (`xclip`, `wl-copy`, `pbcopy`, etc.)

## Installation

### Build from source

Requirements:

- C++17 compatible compiler
- `make`

Clone and build:

```bash
git clone https://github.com/MrJeff1/cbctl.git
cd cbctl
make
```

Run the binary:

```bash
./dist/cbctl
```

Optional install system-wide:

```bash
sudo make install
```

### Linux dependencies

Depending on your system display server:

**X11**

```bash
sudo apt install xclip
```

**Wayland**

```bash
sudo apt install wl-clipboard
```

## Usage

### Copy text

```bash
./cbctl hello world
```

### Copy piped input

```bash
cat file.txt | ./cbctl
```

### Paste clipboard

```bash
./cbctl --paste
```

### Clear clipboard

```bash
./cbctl --clear
```

### Copy file contents

```bash
./cbctl --file image.png
```

### Base64 encode file and copy

```bash
./cbctl --base64 file.bin
```

### View clipboard history

```bash
./cbctl --history
```

### Select item from history

```bash
./cbctl --select
```

### Watch clipboard changes

```bash
./cbctl --watch
```

## Clipboard History

Clipboard history is stored at:

```
~/.local/share/cbctl/history
```

Each copied entry is appended to this file.

## Building Binaries

Build release binaries:

```bash
make release
```

GitHub Actions automatically builds binaries for:

- Linux
- macOS
- Windows

and publishes them to GitHub Releases.

## Roadmap

Planned improvements:

- Wayland/X11 automatic runtime detection
- Fuzzy history search
- Clipboard deduplication
- Encrypted history storage
- Faster clipboard backend integration
- Package manager distribution

## Contributing

Contributions, bug reports, and feature requests are welcome.

If you want to contribute:

1. Fork the repository
2. Create a feature branch
3. Submit a pull request

## Author

Created by **Sheldi**

## License

This project is licensed under the MIT License — see `LICENSE.md` for details.
