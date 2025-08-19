#include "../include/storage.hpp"
#include "../include/crypto.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <filesystem>
#include <nlohmann/json.hpp>

namespace fs = std::filesystem;

namespace pmp {

using json = nlohmann::json;

Storage::Storage(std::string path, std::string masterPassword)
: path_(std::move(path)), masterPassword_(std::move(masterPassword)) {
    load();
}

void Storage::upsert(const std::string &service, const Entry &entry) {
    entries_[service] = entry;
}

std::optional<Entry> Storage::get(const std::string &service) const {
    auto it = entries_.find(service);
    if (it == entries_.end()) return std::nullopt;
    return it->second;
}

bool Storage::remove(const std::string &service) {
    return entries_.erase(service) > 0;
}

std::vector<std::string> Storage::list() const {
    std::vector<std::string> out;
    out.reserve(entries_.size());
    for (auto &p : entries_) out.push_back(p.first);
    return out;
}

void Storage::save() const {
    json j;
    for (auto &p : entries_) {
        j[p.first] = { {"username", p.second.username}, {"password", p.second.password} };
    }
    std::string plaintext = j.dump();
    auto blob = Crypto::encrypt(masterPassword_, plaintext);
    std::ofstream ofs(path_, std::ios::binary | std::ios::trunc);
    ofs.write(reinterpret_cast<const char*>(blob.data()), static_cast<std::streamsize>(blob.size()));
}

void Storage::load() {
    if (!fs::exists(path_)) return; // nothing yet
    std::ifstream ifs(path_, std::ios::binary);
    std::vector<unsigned char> blob((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
    if (blob.empty()) return;
    std::string plaintext = Crypto::decrypt(masterPassword_, blob);
    auto j = json::parse(plaintext);
    for (auto it = j.begin(); it != j.end(); ++it) {
        const auto &val = it->second;
        Entry e; e.username = val.at("username").get<std::string>(); e.password = val.at("password").get<std::string>();
        entries_[it->first] = std::move(e);
    }
}

} // namespace pmp
