#include "map.h"
#include "init.h"
#include "marshall.h"
#include "protocol.h"
#include <iostream>
#include <string>

using namespace std;

/// @warning THIS IS TEST IMPLEMENTATION
int main(){
    auto _g = init();

    if(!_g.has_value()){
        cerr << "Error: " << _g.error() << endl;
        return 1;
    }
    Game g = _g.value();
    g.run();
    for(int i = 0;i < 20;i++)
        g.tick();
    runner::sendCommand("END");
    while(1);
}