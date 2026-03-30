#include "password_generator.h"

#include <iostream>
#include <iomanip>
#include <string>
#include <cstring>

// ─── ANSI Color Codes ───────────────────────────────────────────
namespace color {
    const char* RESET   = "\033[0m";
    const char* RED     = "\033[31m";
    const char* GREEN   = "\033[32m";
    const char* YELLOW  = "\033[33m";
    const char* BLUE    = "\033[34m";
    const char* MAGENTA = "\033[35m";
    const char* CYAN    = "\033[36m";
    const char* BOLD    = "\033[1m";
    const char* DIM     = "\033[2m";
}

// ─── Helpers ────────────────────────────────────────────────────

void printBanner() {
    std::cout << color::CYAN << color::BOLD;
    std::cout << R"(
  ╔═══════════════════════════════════════════╗
  ║        🔐  PASSWORD GENERATOR  🔐        ║
  ║          Secure • Fast • Simple           ║
  ╚═══════════════════════════════════════════╝
)" << color::RESET;
}

void printUsage(const char* progName) {
    std::cout << color::BOLD << "Usage: " << color::RESET
              << progName << " [OPTIONS]\n\n"
              << color::BOLD << "Options:\n" << color::RESET
              << "  -l, --length <N>       Password length (default: 16)\n"
              << "  -c, --count <N>        Number of passwords (default: 1)\n"
              << "  -U, --no-uppercase     Disable uppercase letters\n"
              << "  -w, --no-lowercase     Disable lowercase letters\n"
              << "  -D, --no-digits        Disable digits\n"
              << "  -S, --no-special       Disable special characters\n"
              << "  -a, --no-ambiguous     Exclude ambiguous characters (0O1lI|`'\")\n"
              << "  -e, --exclude <chars>  Exclude specific characters\n"
              << "  -i, --interactive      Interactive mode\n"
              << "  -h, --help             Show this help message\n\n"
              << color::DIM << "Examples:\n" << color::RESET
              << "  " << progName << " -l 24 -c 5\n"
              << "  " << progName << " --no-special --length 20\n"
              << "  " << progName << " -i\n\n";
}

const char* strengthColor(passgen::PasswordStrength s) {
    switch (s) {
        case passgen::PasswordStrength::VERY_WEAK:   return color::RED;
        case passgen::PasswordStrength::WEAK:        return color::RED;
        case passgen::PasswordStrength::MODERATE:    return color::YELLOW;
        case passgen::PasswordStrength::STRONG:      return color::GREEN;
        case passgen::PasswordStrength::VERY_STRONG: return color::GREEN;
        default:                                      return color::RESET;
    }
}

std::string strengthBar(passgen::PasswordStrength s) {
    int filled = 0;
    switch (s) {
        case passgen::PasswordStrength::VERY_WEAK:   filled = 1; break;
        case passgen::PasswordStrength::WEAK:        filled = 2; break;
        case passgen::PasswordStrength::MODERATE:    filled = 3; break;
        case passgen::PasswordStrength::STRONG:      filled = 4; break;
        case passgen::PasswordStrength::VERY_STRONG: filled = 5; break;
    }
    std::string bar = "[";
    for (int i = 0; i < 5; ++i) {
        bar += (i < filled) ? "██" : "░░";
    }
    bar += "]";
    return bar;
}

void printPassword(const std::string& password, int index = -1) {
    auto strength = passgen::PasswordGenerator::evaluateStrength(password);
    double entropy = passgen::PasswordGenerator::calculateEntropy(password);

    if (index >= 0) {
        std::cout << color::DIM << "  #" << std::setw(2) << (index + 1) << "  " << color::RESET;
    } else {
        std::cout << "  ";
    }

    std::cout << color::BOLD << password << color::RESET
              << "  " << strengthColor(strength)
              << strengthBar(strength) << " "
              << passgen::PasswordGenerator::strengthToString(strength)
              << color::RESET
              << color::DIM << " (" << std::fixed << std::setprecision(1)
              << entropy << " bits)" << color::RESET
              << "\n";
}

// ─── Interactive Mode ───────────────────────────────────────────

void interactiveMode() {
    passgen::PasswordGenerator gen;

    while (true) {
        std::cout << "\n" << color::CYAN << "─── Password Generator Menu ───" << color::RESET << "\n\n";
        std::cout << "  1) Generate password(s)\n"
                  << "  2) Set length         (current: " << gen.getConfig().length << ")\n"
                  << "  3) Toggle uppercase   (" << (gen.getConfig().useUppercase ? "ON" : "OFF") << ")\n"
                  << "  4) Toggle lowercase   (" << (gen.getConfig().useLowercase ? "ON" : "OFF") << ")\n"
                  << "  5) Toggle digits      (" << (gen.getConfig().useDigits ? "ON" : "OFF") << ")\n"
                  << "  6) Toggle special     (" << (gen.getConfig().useSpecial ? "ON" : "OFF") << ")\n"
                  << "  7) Toggle ambiguous   (exclude: " << (gen.getConfig().excludeAmbiguous ? "YES" : "NO") << ")\n"
                  << "  8) Show character pool\n"
                  << "  9) Check a password\n"
                  << "  0) Exit\n\n"
                  << color::BOLD << "  Choice: " << color::RESET;

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }

        switch (choice) {
            case 1: {
                std::cout << "  How many? ";
                int count;
                std::cin >> count;
                if (count < 1) count = 1;
                if (count > 100) count = 100;

                std::cout << "\n";
                try {
                    auto passwords = gen.generateMultiple(count);
                    for (int i = 0; i < count; ++i) {
                        printPassword(passwords[i], count > 1 ? i : -1);
                    }
                } catch (const std::exception& e) {
                    std::cout << color::RED << "  Error: " << e.what() << color::RESET << "\n";
                }
                break;
            }
            case 2: {
                std::cout << "  Enter length (1-10000): ";
                int len;
                std::cin >> len;
                try {
                    gen.setLength(len);
                    std::cout << color::GREEN << "  ✓ Length set to " << len << color::RESET << "\n";
                } catch (const std::exception& e) {
                    std::cout << color::RED << "  Error: " << e.what() << color::RESET << "\n";
                }
                break;
            }
            case 3:
                gen.setUppercase(!gen.getConfig().useUppercase);
                std::cout << color::GREEN << "  ✓ Uppercase: "
                          << (gen.getConfig().useUppercase ? "ON" : "OFF") << color::RESET << "\n";
                break;
            case 4:
                gen.setLowercase(!gen.getConfig().useLowercase);
                std::cout << color::GREEN << "  ✓ Lowercase: "
                          << (gen.getConfig().useLowercase ? "ON" : "OFF") << color::RESET << "\n";
                break;
            case 5:
                gen.setDigits(!gen.getConfig().useDigits);
                std::cout << color::GREEN << "  ✓ Digits: "
                          << (gen.getConfig().useDigits ? "ON" : "OFF") << color::RESET << "\n";
                break;
            case 6:
                gen.setSpecial(!gen.getConfig().useSpecial);
                std::cout << color::GREEN << "  ✓ Special: "
                          << (gen.getConfig().useSpecial ? "ON" : "OFF") << color::RESET << "\n";
                break;
            case 7:
                gen.setExcludeAmbiguous(!gen.getConfig().excludeAmbiguous);
                std::cout << color::GREEN << "  ✓ Exclude ambiguous: "
                          << (gen.getConfig().excludeAmbiguous ? "YES" : "NO") << color::RESET << "\n";
                break;
            case 8:
                std::cout << color::DIM << "  Pool: " << color::RESET
                          << gen.getCharacterPool() << "\n"
                          << color::DIM << "  Size: " << gen.getCharacterPool().size()
                          << " characters" << color::RESET << "\n";
                break;
            case 9: {
                std::cout << "  Enter password to check: ";
                std::string pw;
                std::cin >> pw;
                printPassword(pw);
                break;
            }
            case 0:
                std::cout << color::DIM << "  Goodbye! 👋\n" << color::RESET;
                return;
            default:
                std::cout << color::RED << "  Invalid choice." << color::RESET << "\n";
        }
    }
}

// ─── Main ───────────────────────────────────────────────────────

int main(int argc, char* argv[]) {
    passgen::PasswordConfig config;
    int count = 1;
    bool interactive = false;

    // Parse command-line arguments
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "-h" || arg == "--help") {
            printBanner();
            printUsage(argv[0]);
            return 0;
        }
        else if (arg == "-i" || arg == "--interactive") {
            interactive = true;
        }
        else if (arg == "-l" || arg == "--length") {
            if (i + 1 < argc) config.length = std::stoi(argv[++i]);
        }
        else if (arg == "-c" || arg == "--count") {
            if (i + 1 < argc) count = std::stoi(argv[++i]);
        }
        else if (arg == "-U" || arg == "--no-uppercase") {
            config.useUppercase = false;
        }
        else if (arg == "-w" || arg == "--no-lowercase") {
            config.useLowercase = false;
        }
        else if (arg == "-D" || arg == "--no-digits") {
            config.useDigits = false;
        }
        else if (arg == "-S" || arg == "--no-special") {
            config.useSpecial = false;
        }
        else if (arg == "-a" || arg == "--no-ambiguous") {
            config.excludeAmbiguous = true;
        }
        else if (arg == "-e" || arg == "--exclude") {
            if (i + 1 < argc) config.excludeChars = argv[++i];
        }
        else {
            std::cerr << "Unknown option: " << arg << "\n";
            printUsage(argv[0]);
            return 1;
        }
    }

    printBanner();

    if (interactive) {
        interactiveMode();
        return 0;
    }

    // CLI mode
    try {
        passgen::PasswordGenerator gen(config);
        auto passwords = gen.generateMultiple(count);

        for (int i = 0; i < count; ++i) {
            printPassword(passwords[i], count > 1 ? i : -1);
        }
        std::cout << "\n";
    } catch (const std::exception& e) {
        std::cerr << color::RED << "Error: " << e.what() << color::RESET << "\n";
        return 1;
    }

    return 0;
}

