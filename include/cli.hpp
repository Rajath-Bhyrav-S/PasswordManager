#pragma once
#include <string>

namespace pmp {

class Storage; // fwd

class CLI {
public:
    static int run(int argc, char** argv);
};

}
