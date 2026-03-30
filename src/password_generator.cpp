#include "password_generator.h"

#include <algorithm>
#include <cmath>
#include <set>
#include <chrono>

namespace passgen {

// ─── Constructors ───────────────────────────────────────────────

PasswordGenerator::PasswordGenerator() {
    auto seed = std::chrono::high_resolution_clock::now().time_since_epoch().count();
    rng_.seed(static_cast<std::mt19937::result_type>(seed));
}

PasswordGenerator::PasswordGenerator(const PasswordConfig& config)
    : config_(config)
{
    auto seed = std::chrono::high_resolution_clock::now().time_since_epoch().count();
    rng_.seed(static_cast<std::mt19937::result_type>(seed));
    validateConfig();
}

// ─── Fluent Setters ─────────────────────────────────────────────

PasswordGenerator& PasswordGenerator::setLength(int length) {
    config_.length = length;
    return *this;
}

PasswordGenerator& PasswordGenerator::setUppercase(bool enabled) {
    config_.useUppercase = enabled;
    return *this;
}

PasswordGenerator& PasswordGenerator::setLowercase(bool enabled) {
    config_.useLowercase = enabled;
    return *this;
}

PasswordGenerator& PasswordGenerator::setDigits(bool enabled) {
    config_.useDigits = enabled;
    return *this;
}

PasswordGenerator& PasswordGenerator::setSpecial(bool enabled) {
    config_.useSpecial = enabled;
    return *this;
}

PasswordGenerator& PasswordGenerator::setExcludeAmbiguous(bool enabled) {
    config_.excludeAmbiguous = enabled;
    return *this;
}

PasswordGenerator& PasswordGenerator::setCustomChars(const std::string& chars) {
    config_.customChars = chars;
    return *this;
}

PasswordGenerator& PasswordGenerator::setExcludeChars(const std::string& chars) {
    config_.excludeChars = chars;
    return *this;
}

PasswordGenerator& PasswordGenerator::setConfig(const PasswordConfig& config) {
    config_ = config;
    validateConfig();
    return *this;
}

// ─── Generation ─────────────────────────────────────────────────

std::string PasswordGenerator::generate() const {
    validateConfig();

    std::string pool = buildCharacterPool();
    if (pool.empty()) {
        throw std::runtime_error("Character pool is empty. Enable at least one character set.");
    }

    std::uniform_int_distribution<size_t> dist(0, pool.size() - 1);

    // Phase 1: Guarantee at least one char from each enabled category
    std::string password;
    password.reserve(config_.length);

    auto pickFrom = [&](const std::string& source) {
        std::string filtered;
        for (char c : source) {
            if (pool.find(c) != std::string::npos) {
                filtered += c;
            }
        }
        if (!filtered.empty()) {
            std::uniform_int_distribution<size_t> d(0, filtered.size() - 1);
            password += filtered[d(rng_)];
        }
    };

    if (config_.useUppercase)  pickFrom(UPPERCASE_CHARS);
    if (config_.useLowercase)  pickFrom(LOWERCASE_CHARS);
    if (config_.useDigits)     pickFrom(DIGIT_CHARS);
    if (config_.useSpecial)    pickFrom(SPECIAL_CHARS);

    // Phase 2: Fill the rest randomly
    while (static_cast<int>(password.size()) < config_.length) {
        password += pool[dist(rng_)];
    }

    // Phase 3: Shuffle to avoid predictable positions
    std::shuffle(password.begin(), password.end(), rng_);

    return password;
}

std::vector<std::string> PasswordGenerator::generateMultiple(int count) const {
    if (count <= 0) {
        throw std::invalid_argument("Count must be positive.");
    }

    std::vector<std::string> passwords;
    passwords.reserve(count);

    for (int i = 0; i < count; ++i) {
        passwords.push_back(generate());
    }

    return passwords;
}

// ─── Strength Analysis ─────────────────────────────────────────

PasswordStrength PasswordGenerator::evaluateStrength(const std::string& password) {
    double entropy = calculateEntropy(password);

    if (entropy < 28)       return PasswordStrength::VERY_WEAK;
    else if (entropy < 36)  return PasswordStrength::WEAK;
    else if (entropy < 60)  return PasswordStrength::MODERATE;
    else if (entropy < 80)  return PasswordStrength::STRONG;
    else                    return PasswordStrength::VERY_STRONG;
}

std::string PasswordGenerator::strengthToString(PasswordStrength strength) {
    switch (strength) {
        case PasswordStrength::VERY_WEAK:   return "Very Weak";
        case PasswordStrength::WEAK:        return "Weak";
        case PasswordStrength::MODERATE:    return "Moderate";
        case PasswordStrength::STRONG:      return "Strong";
        case PasswordStrength::VERY_STRONG: return "Very Strong";
        default:                            return "Unknown";
    }
}

double PasswordGenerator::calculateEntropy(const std::string& password) {
    if (password.empty()) return 0.0;

    bool hasLower   = false;
    bool hasUpper   = false;
    bool hasDigit   = false;
    bool hasSpecial = false;

    for (char c : password) {
        if (std::islower(static_cast<unsigned char>(c)))      hasLower = true;
        else if (std::isupper(static_cast<unsigned char>(c))) hasUpper = true;
        else if (std::isdigit(static_cast<unsigned char>(c))) hasDigit = true;
        else                                                   hasSpecial = true;
    }

    int poolSize = 0;
    if (hasLower)   poolSize += 26;
    if (hasUpper)   poolSize += 26;
    if (hasDigit)   poolSize += 10;
    if (hasSpecial) poolSize += 32;

    if (poolSize == 0) return 0.0;

    return password.length() * std::log2(poolSize);
}

// ─── Getters ────────────────────────────────────────────────────

const PasswordConfig& PasswordGenerator::getConfig() const {
    return config_;
}

std::string PasswordGenerator::getCharacterPool() const {
    return buildCharacterPool();
}

// ─── Private Helpers ────────────────────────────────────────────

std::string PasswordGenerator::buildCharacterPool() const {
    std::string pool;

    if (config_.useUppercase) pool += UPPERCASE_CHARS;
    if (config_.useLowercase) pool += LOWERCASE_CHARS;
    if (config_.useDigits)    pool += DIGIT_CHARS;
    if (config_.useSpecial)   pool += SPECIAL_CHARS;

    pool += config_.customChars;

    // Remove ambiguous characters
    if (config_.excludeAmbiguous) {
        std::string filtered;
        for (char c : pool) {
            if (std::string(AMBIGUOUS_CHARS).find(c) == std::string::npos) {
                filtered += c;
            }
        }
        pool = filtered;
    }

    // Remove excluded characters
    if (!config_.excludeChars.empty()) {
        std::string filtered;
        for (char c : pool) {
            if (config_.excludeChars.find(c) == std::string::npos) {
                filtered += c;
            }
        }
        pool = filtered;
    }

    // Remove duplicates while preserving order
    std::string unique;
    std::set<char> seen;
    for (char c : pool) {
        if (seen.insert(c).second) {
            unique += c;
        }
    }

    return unique;
}

void PasswordGenerator::validateConfig() const {
    if (config_.length < 1) {
        throw std::invalid_argument("Password length must be at least 1.");
    }
    if (config_.length > 10000) {
        throw std::invalid_argument("Password length must not exceed 10,000.");
    }
    if (!config_.useUppercase && !config_.useLowercase &&
        !config_.useDigits && !config_.useSpecial &&
        config_.customChars.empty()) {
        throw std::invalid_argument("At least one character set must be enabled.");
    }
}

} // namespace passgen
