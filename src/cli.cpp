#include "../include/cli.hpp"
#include "../include/storage.hpp"
#include <iostream>
#include <memory>
#include <iomanip>
#include <nlohmann/json.hpp>

namespace pmp {

namespace {
void printHelp() {
    std::cout << "Password Manager CLI\n"
              << "Commands:\n"
              << "  init <vault-file> - create or open vault (will prompt for master password)\n"
              << "  add <vault-file> <service> <username> <password>\n"
              << "  get <vault-file> <service>\n"
              << "  list <vault-file>\n"
              << "  remove <vault-file> <service>\n"
              << "  help\n";
}

std::string promptHidden(const std::string &msg) {
    std::string pw;
    std::cout << msg;
    std::getline(std::cin, pw);
    return pw;
}
}

int CLI::run(int argc, char** argv) {
    if (argc < 2) { printHelp(); return 1; }
    std::string cmd = argv[1];
    if (cmd == "help") { printHelp(); return 0; }
    if (cmd == "init" || cmd == "add" || cmd == "get" || cmd == "list" || cmd == "remove") {
        if (argc < 3) { std::cerr << "Vault file required\n"; return 1; }
        std::string vault = argv[2];
        std::string master = promptHidden("Master password: ");
        Storage store(vault, master);
        if (cmd == "add") {
            if (argc < 6) { std::cerr << "Usage: add <vault> <service> <username> <password>\n"; return 1; }
            store.upsert(argv[3], Entry{argv[4], argv[5]});
            store.save();
            std::cout << "Saved entry for service '" << argv[3] << "'\n";
        } else if (cmd == "get") {
            if (argc < 4) { std::cerr << "Usage: get <vault> <service>\n"; return 1; }
            auto e = store.get(argv[3]);
            if (!e) { std::cerr << "Not found\n"; return 2; }
            std::cout << "Service: " << argv[3] << "\nUsername: " << e->username << "\nPassword: " << e->password << "\n";
        } else if (cmd == "list") {
            auto names = store.list();
            for (auto &n : names) std::cout << n << "\n";
        } else if (cmd == "remove") {
            if (argc < 4) { std::cerr << "Usage: remove <vault> <service>\n"; return 1; }
            if (store.remove(argv[3])) { store.save(); std::cout << "Removed\n"; }
            else std::cout << "Not found\n";
        } else if (cmd == "init") {
            store.save();
            std::cout << "Vault initialized (or updated).\n";
        }
        return 0;
    }
    printHelp();
    return 1;
}

} // namespace pmp
