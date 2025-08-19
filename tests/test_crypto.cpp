#include "../include/crypto.hpp"
#include <cassert>
#include <iostream>

using namespace pmp;

int main(){
    std::string pw = "master123";
    std::string msg = "hello secret";
    auto blob = Crypto::encrypt(pw, msg);
    auto dec = Crypto::decrypt(pw, blob);
    assert(dec == msg);
    std::cout << "test_crypto passed\n";
    return 0;
}
