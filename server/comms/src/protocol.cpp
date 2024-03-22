#include "protocol.h"

using namespace std;
using namespace runner;

data_stream runner::read(Status &s){
    string status;
    cin >> status;
    cin.ignore();
    if(status == "OK"){
        s = Status::Ok;
    }else if(status == "DIED"){
        s = Status::Died;
    }else{
        s = Status::Error;
    }

    data_stream out;
    string tmp;

    while(getline(cin, tmp) && tmp != dot){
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
    if(payload != "")
        cout << "\n" << payload;
    cout << "\n" << dot << endl;
}
