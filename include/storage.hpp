#pragma once
#include <string>
#include <unordered_map>
#include <optional>
#include <vector>

namespace pmp {

struct Entry {
    std::string username;
    std::string password; // decrypted in-memory only
};

// In-memory model + persistence to encrypted file
class Storage {
public:
    // Load from disk (if exists). password = master password for encryption.
    Storage(std::string path, std::string masterPassword);

    // Add or update an entry (service -> Entry)
    void upsert(const std::string &service, const Entry &entry);

    // Get entry (service)
    std::optional<Entry> get(const std::string &service) const;

    // Remove entry
    bool remove(const std::string &service);

    // List all service names
    std::vector<std::string> list() const;

    // Persist to disk (encrypted)
    void save() const;

private:
    std::string path_;
    std::string masterPassword_;
    std::unordered_map<std::string, Entry> entries_;

    void load();
};

}
