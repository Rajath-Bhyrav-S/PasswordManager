#include "../include/storage.hpp"
#include <cassert>
#include <iostream>
#include <cstdio>

using namespace pmp;

int main(){
    const char* vault = "test_vault.pmp";
    std::remove(vault);
    Storage store(vault, "master123");
    store.upsert("github", Entry{"user", "pass"});
    store.save();

    Storage store2(vault, "master123");
    auto e = store2.get("github");
    assert(e && e->username == "user" && e->password == "pass");
    std::cout << "test_storage passed\n";
    std::remove(vault);
    return 0;
}
