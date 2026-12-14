#include "map.h"
#include "init.h"
#include "marshall.h"
#include "protocol.h"
#include <iostream>
#include <string>
#include <unistd.h>

using namespace std;

/// @warning THIS IS TEST IMPLEMENTATION
int main(){
    auto _g = init();

    if(!_g.has_value()){
        cerr << "Error: " << _g.error() << endl;
        return 1;
    }
    Game g = std::move(_g.value());
    g.run();
    runner::sendCommand("END");
    pause();
}