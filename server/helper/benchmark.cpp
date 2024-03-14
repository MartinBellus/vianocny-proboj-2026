#include "marching.h"
#include<chrono>
#include<iostream>
#include<set>

using namespace std;

void noBlockingPoints(int iterations){
    cout << "No blocking points " << iterations << " iterations" << endl;
    auto start = chrono::high_resolution_clock::now();
    for(int i = 0; i < iterations; i++){
        Point a(rand()%1000, rand()%1000), b(rand()%1000, rand()%1000);
        ray_marching(a, b);
    }
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
    cout << "Time taken: " << duration.count() << " microseconds" << endl;
}

void randomBlockingPoints(int iterations){
    cout << "Random blocking points " << iterations << " iterations" << endl;
    auto blocking = [](Point p){return rand()%1000 ==1;};
    auto start = chrono::high_resolution_clock::now();
    for(int i = 0; i < iterations;i++){
        Point a(rand()%10000, rand()%10000), b(rand()%10000, rand()%10000);
        ray_marching(a, b, blocking);
    }
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
    cout << "Time taken: " << duration.count() << " microseconds" << endl << endl;
}

void setBlockingPoints(int iterations,int blocked_cnt){
    cout << "Set blocking points " << iterations << " iterations" << endl << endl;
    set<Point> blocked;
    for(int i = 0;i < blocked_cnt;i++){
        blocked.insert(Point(rand()%1000, rand()%1000));
    }
    auto blocking = [&blocked](Point p){return blocked.count(p);};
    auto start = chrono::high_resolution_clock::now();
    for(int i = 0; i < iterations; i++){
        Point a(rand()%1000, rand()%1000), b(rand()%1000, rand()%1000);
        ray_marching(a, b, blocking);
    }
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
    cout << "Time taken: " << duration.count() << " microseconds" << endl << endl;
}

void calculateFov(int iterations, int map_size, int blocked_cnt){
    cout << "Calculate Fov: " << iterations << " iterations, " << map_size << " map size, " << blocked_cnt << " blocked" << endl;
    vector<vector<bool>> blocked(map_size,vector<bool>(map_size, false));
    for(int i = 0;i<blocked_cnt;i++){
        blocked[rand()%map_size][rand()%map_size] = true;
    }
    auto blocking = [&](Point a){
        return a.x >= 0 && a.x < map_size && a.y >= 0 && a.y < map_size ? blocked[a.y][a.x] : 0;
    };
    auto start = chrono::high_resolution_clock::now();
    for(int i = 0; i < iterations; i++){
        Point a(rand()%map_size, rand()%map_size);
        fov(a, map_size, blocking);
    }
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
    cout << "Time taken: " << duration.count() << " microseconds" << endl << endl;
}

int main(){
    cout << "Benchmarking..." << endl;

    noBlockingPoints(1000);

    randomBlockingPoints(1000);

    setBlockingPoints(1000, 1000);

    calculateFov(1, 200, 100);

    calculateFov(1, 200, 0);

    calculateFov(1, 1000, 1000);
}
