#include<bits/stdc++.h>
#include "marching.h"

using namespace std;

set<Point> blocked;

bool isBlocked(Point p){
    return blocked.count(p);
}   

int main(int argc, char* argv[]){
    if(argc < 5){
        return 1;
    }
    Point a(stoi(argv[1]),stoi(argv[2])),b(stoi(argv[3]),stoi(argv[4]));
    for(int i = 5; i < argc; i+=2){
        blocked.insert(Point(stoi(argv[i]),stoi(argv[i+1])));
    }
    vector<Point> r = ray_marching(a, b, isBlocked);
    for(auto i : r){
        cout << i.x << " " << i.y << endl;
    }
    return 0;
}
