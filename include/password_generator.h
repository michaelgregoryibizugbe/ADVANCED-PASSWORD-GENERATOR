#ifndef PASSWORD_GENERATOR_H
#define PASSWORD_GENERATOR_H

#include <string>
#include <vector>
#include <random>
#include <stdexcept>

namespace passgen {

// ─── Configuration ──────────────────────────────────────────────
struct PasswordConfig {
    int length             = 16;
    bool useUppercase      = true;
    bool useLowercase      = true;
    bool useDigits         = true;
    bool useSpecial        = true;
    bool excludeAmbiguous  = false;   // exclude 0, O, l, 1, I, etc.
    std::string customChars;          // additional custom characters
    std::string excludeChars;         // characters to exclude
};

// ─── Strength Rating ────────────────────────────────────────────
enum class PasswordStrength {
    VERY_WEAK,
    WEAK,
    MODERATE,
    STRONG,
    VERY_STRONG
};

// ─── Generator Class ────────────────────────────────────────────
class PasswordGenerator {
public:
    PasswordGenerator();
    explicit PasswordGenerator(const PasswordConfig& config);

    // Setters (fluent interface)
    PasswordGenerator& setLength(int length);
    PasswordGenerator& setUppercase(bool enabled);
    PasswordGenerator& setLowercase(bool enabled);
    PasswordGenerator& setDigits(bool enabled);
    PasswordGenerator& setSpecial(bool enabled);
    PasswordGenerator& setExcludeAmbiguous(bool enabled);
    PasswordGenerator& setCustomChars(const std::string& chars);
    PasswordGenerator& setExcludeChars(const std::string& chars);
    PasswordGenerator& setConfig(const PasswordConfig& config);

    // Generation
    std::string generate() const;
    std::vector<std::string> generateMultiple(int count) const;

    // Analysis
    static PasswordStrength evaluateStrength(const std::string& password);
    static std::string strengthToString(PasswordStrength strength);
    static double calculateEntropy(const std::string& password);

    // Getters
    const PasswordConfig& getConfig() const;
    std::string getCharacterPool() const;

private:
    PasswordConfig config_;
    mutable std::mt19937 rng_;

    std::string buildCharacterPool() const;
    void validateConfig() const;

    static constexpr const char* UPPERCASE_CHARS   = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    static constexpr const char* LOWERCASE_CHARS   = "abcdefghijklmnopqrstuvwxyz";
    static constexpr const char* DIGIT_CHARS       = "0123456789";
    static constexpr const char* SPECIAL_CHARS     = "!@#$%^&*()_+-=[]{}|;':\",./<>?`~";
    static constexpr const char* AMBIGUOUS_CHARS   = "0O1lI|`'\"";
};

} // namespace passgen

#endif // PASSWORD_GENERATOR_H
