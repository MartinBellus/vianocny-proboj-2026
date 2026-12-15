#include "protocol.h"

using namespace std;
using namespace runner;

namespace {
bool read_line(istream &in, string &line){
    if(!getline(in, line))
        return false;
    if(!line.empty() && line.back() == '\r')
        line.pop_back();
    return true;
}
}

data_stream runner::read(Status &s){
    string status;
    read_line(cin, status);
    if(status == "OK"){
        s = Status::Ok;
    }else if(status == "DIED"){
        s = Status::Died;
    }else{
        s = Status::Error;
    }

    data_stream out;
    string tmp;

    while(read_line(cin, tmp) && tmp != dot){
        out << tmp << "\n";
    }

    return out;
}

void runner::sendCommand(const string command){
    cout << command << "\n" << dot << endl;
}

void runner::sendCommand(const string command, const string &payload){
    cout << command << "\n" << payload << "\n" << dot << endl;
}

void runner::sendCommand(const string command,const vector<string> &args, const string &payload){
    cout << command;
    for(string s : args)
        cout << " " << s;
    cout << "\n";
    if(payload != "")
        cout << payload;
    cout << dot << endl;
}
