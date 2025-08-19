#pragma once
#include <string>
#include <vector>

namespace pmp {

// Simple cryptography wrapper using OpenSSL EVP APIs (AES-256-GCM)
class Crypto final {
public:
    static constexpr size_t KEY_SIZE = 32; // 256-bit
    static constexpr size_t SALT_SIZE = 16;
    static constexpr size_t IV_SIZE = 12; // GCM standard 96-bit
    static constexpr size_t TAG_SIZE = 16;
    static constexpr int    PBKDF2_ITERATIONS = 150000; // Reasonable default

    // Derive key from password + salt
    static std::vector<unsigned char> deriveKey(const std::string &password, const std::vector<unsigned char>& salt);

    // Encrypt plaintext. Returns concatenated salt|iv|ciphertext|tag (binary)
    static std::vector<unsigned char> encrypt(const std::string &password, const std::string &plaintext);

    // Decrypt blob produced by encrypt
    static std::string decrypt(const std::string &password, const std::vector<unsigned char>& blob);
};

}
