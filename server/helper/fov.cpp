#include<bits/stdc++.h>
#include "marching.h"

using namespace std;

set<Point> blocked;

bool isBlocked(Point p){
    return blocked.count(p);
}   

int main(int argc, char* argv[]){
    if(argc < 3){
        return 1;
    }
    Point a(stoi(argv[1]),stoi(argv[2]));
    for(int i = 3; i < argc; i+=2){
        blocked.insert(Point(stoi(argv[i]),stoi(argv[i+1])));
    }
    vector<Point> r = fov(a, 4, isBlocked);
    for(auto i : r){
        cout << i.x << " " << i.y << endl;
    }
    return 0;
}
