#include <iostream>
#include <sstream>
#include <string>


using namespace std;
using data_stream = std::stringstream;

string dot = ".";

data_stream read(){
    string tmp;
    data_stream ret;

    while(getline(cin, tmp) && tmp != dot){
        ret << tmp << "\n";
    }

    return ret;
}

void send(const string &s){
    cout << s << "\n" << dot << endl;
}

void send(){
    cout << dot << endl;
}

int main() {
    // init
    data_stream map_data = read();
    cout << dot << endl;

    cerr << "INIT" << endl << map_data.str() << endl;

    int round = 0;
    while(round < 10){
        // round
        data_stream game_data = read();

        cerr << "ROUND " << round << endl << game_data.str() << endl;
        send();

        round++;
    }
}