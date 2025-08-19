#include "../include/crypto.hpp"
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <openssl/err.h>
#include <stdexcept>
#include <sstream>
#include <cstring>

namespace pmp {

namespace {

[[noreturn]] void throwOpenSSLError(const char* msg) {
    unsigned long err = ERR_get_error();
    char buf[256];
    ERR_error_string_n(err, buf, sizeof(buf));
    std::ostringstream oss; oss << msg << ": " << buf;
    throw std::runtime_error(oss.str());
}

} // namespace

std::vector<unsigned char> Crypto::deriveKey(const std::string &password, const std::vector<unsigned char>& salt) {
    std::vector<unsigned char> key(KEY_SIZE);
    if (PKCS5_PBKDF2_HMAC(password.c_str(), static_cast<int>(password.size()), salt.data(), static_cast<int>(salt.size()), PBKDF2_ITERATIONS, EVP_sha256(), static_cast<int>(key.size()), key.data()) != 1) {
        throwOpenSSLError("PBKDF2 failed");
    }
    return key;
}

std::vector<unsigned char> Crypto::encrypt(const std::string &password, const std::string &plaintext) {
    std::vector<unsigned char> salt(SALT_SIZE);
    if (RAND_bytes(salt.data(), static_cast<int>(salt.size())) != 1) throwOpenSSLError("RAND_bytes salt");

    auto key = deriveKey(password, salt);

    std::vector<unsigned char> iv(IV_SIZE);
    if (RAND_bytes(iv.data(), static_cast<int>(iv.size())) != 1) throwOpenSSLError("RAND_bytes iv");

    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    if (!ctx) throw std::runtime_error("EVP_CIPHER_CTX_new failed");

    std::vector<unsigned char> ciphertext(plaintext.size() + 16); // allow expansion
    int len = 0, ciphertext_len = 0;

    if (EVP_EncryptInit_ex(ctx, EVP_aes_256_gcm(), nullptr, nullptr, nullptr) != 1)
        throwOpenSSLError("EncryptInit");

    if (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN, static_cast<int>(iv.size()), nullptr) != 1)
        throwOpenSSLError("SET_IVLEN");

    if (EVP_EncryptInit_ex(ctx, nullptr, nullptr, key.data(), iv.data()) != 1)
        throwOpenSSLError("EncryptInit key/iv");

    if (EVP_EncryptUpdate(ctx, ciphertext.data(), &len, reinterpret_cast<const unsigned char*>(plaintext.data()), static_cast<int>(plaintext.size())) != 1)
        throwOpenSSLError("EncryptUpdate");
    ciphertext_len = len;

    if (EVP_EncryptFinal_ex(ctx, ciphertext.data() + len, &len) != 1)
        throwOpenSSLError("EncryptFinal");
    ciphertext_len += len;

    std::vector<unsigned char> tag(TAG_SIZE);
    if (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_GET_TAG, TAG_SIZE, tag.data()) != 1)
        throwOpenSSLError("GET_TAG");

    EVP_CIPHER_CTX_free(ctx);

    ciphertext.resize(ciphertext_len);

    // Concatenate salt|iv|ciphertext|tag
    std::vector<unsigned char> out;
    out.reserve(salt.size() + iv.size() + ciphertext.size() + tag.size());
    out.insert(out.end(), salt.begin(), salt.end());
    out.insert(out.end(), iv.begin(), iv.end());
    out.insert(out.end(), ciphertext.begin(), ciphertext.end());
    out.insert(out.end(), tag.begin(), tag.end());

    return out;
}

std::string Crypto::decrypt(const std::string &password, const std::vector<unsigned char>& blob) {
    if (blob.size() < SALT_SIZE + IV_SIZE + TAG_SIZE) throw std::runtime_error("Blob too small");
    const unsigned char* p = blob.data();
    std::vector<unsigned char> salt(p, p + SALT_SIZE); p += SALT_SIZE;
    std::vector<unsigned char> iv(p, p + IV_SIZE); p += IV_SIZE;
    if (blob.size() < SALT_SIZE + IV_SIZE + TAG_SIZE) throw std::runtime_error("Invalid blob sizes");
    size_t ct_and_tag = blob.size() - SALT_SIZE - IV_SIZE;
    if (ct_and_tag < TAG_SIZE) throw std::runtime_error("Invalid sizes");
    size_t ct_size = ct_and_tag - TAG_SIZE;
    std::vector<unsigned char> ciphertext(p, p + ct_size); p += ct_size;
    std::vector<unsigned char> tag(p, p + TAG_SIZE);

    auto key = deriveKey(password, salt);

    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    if (!ctx) throw std::runtime_error("EVP_CIPHER_CTX_new failed");

    int len = 0, plaintext_len = 0;
    std::vector<unsigned char> plaintext(ciphertext.size());

    if (EVP_DecryptInit_ex(ctx, EVP_aes_256_gcm(), nullptr, nullptr, nullptr) != 1)
        throwOpenSSLError("DecryptInit");
    if (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN, static_cast<int>(iv.size()), nullptr) != 1)
        throwOpenSSLError("SET_IVLEN");
    if (EVP_DecryptInit_ex(ctx, nullptr, nullptr, key.data(), iv.data()) != 1)
        throwOpenSSLError("DecryptInit key/iv");

    if (EVP_DecryptUpdate(ctx, plaintext.data(), &len, ciphertext.data(), static_cast<int>(ciphertext.size())) != 1)
        throwOpenSSLError("DecryptUpdate");
    plaintext_len = len;

    if (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_TAG, TAG_SIZE, tag.data()) != 1)
        throwOpenSSLError("SET_TAG");

    int ret = EVP_DecryptFinal_ex(ctx, plaintext.data() + len, &len);
    EVP_CIPHER_CTX_free(ctx);
    if (ret <= 0) throw std::runtime_error("Decryption failed (auth tag mismatch?)");
    plaintext_len += len;

    return std::string(reinterpret_cast<char*>(plaintext.data()), plaintext_len);
}

} // namespace pmp
