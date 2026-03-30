# 🔐 Password Generator

A fast, secure, and customizable command-line password generator written in modern C++17.

## Features

- **Cryptographically-aware** — uses Mersenne Twister (`mt19937`) seeded with high-resolution clock
- **Guaranteed diversity** — ensures at least one character from each enabled category
- **Strength analysis** — entropy calculation and visual strength meter
- **Fluent API** — chainable configuration for library use
- **Interactive & CLI modes** — use it your way
- **Ambiguous char exclusion** — avoid confusing chars like `0/O`, `1/l/I`

## Build

```bash
git clone https://github.com/michaelgregoryibizugbe/ADVANCED-PASSWORD-GENERATOR.git
cd password-generator
mkdir build && cd build
cmake ..
make
```

## Usage

### Quick Generate
```bash
./passgen                          # 1 password, 16 chars, all character types
./passgen -l 32                    # 32-character password
./passgen -l 24 -c 10             # 10 passwords, 24 chars each
./passgen --no-special -l 20      # No special characters
./passgen -a                       # Exclude ambiguous characters
./passgen -e "{}[]"               # Exclude specific characters
```

### Interactive Mode
```bash
./passgen -i
```

### All Options
| Flag | Long | Description |
|------|------|-------------|
| `-l` | `--length <N>` | Password length (default: 16) |
| `-c` | `--count <N>` | Number of passwords (default: 1) |
| `-U` | `--no-uppercase` | Disable uppercase letters |
| `-w` | `--no-lowercase` | Disable lowercase letters |
| `-D` | `--no-digits` | Disable digits |
| `-S` | `--no-special` | Disable special characters |
| `-a` | `--no-ambiguous` | Exclude ambiguous characters |
| `-e` | `--exclude <chars>` | Exclude specific characters |
| `-i` | `--interactive` | Launch interactive mode |
| `-h` | `--help` | Show help |

## Library Usage

```cpp
#include "password_generator.h"

// Fluent API
passgen::PasswordGenerator gen;
std::string pw = gen.setLength(32)
                    .setSpecial(false)
                    .setExcludeAmbiguous(true)
                    .generate();

// Config struct
passgen::PasswordConfig cfg;
cfg.length = 24;
cfg.useSpecial = false;
passgen::PasswordGenerator gen2(cfg);
auto passwords = gen2.generateMultiple(5);

// Strength check
auto strength = passgen::PasswordGenerator::evaluateStrength("MyP@ssw0rd!");
double entropy = passgen::PasswordGenerator::calculateEntropy("MyP@ssw0rd!");
```

## Strength Meter

| Rating | Entropy (bits) | Bar |
|--------|---------------|-----|
| Very Weak | < 28 | `[██░░░░░░░░]` |
| Weak | 28–35 | `[████░░░░░░]` |
| Moderate | 36–59 | `[██████░░░░]` |
| Strong | 60–79 | `[████████░░]` |
| Very Strong | 80+ | `[██████████]` |

## License

MIT License — see [LICENSE](LICENSE) for details.
