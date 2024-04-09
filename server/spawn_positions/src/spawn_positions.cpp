#include "spawn_positions.h"

#include <cassert>
#include <queue>
#include <numeric>

namespace {
    std::vector<std::vector<Point>> get_clusters(std::vector<Point> positions, unsigned k) {
        std::vector<bool> used(positions.size(), false); 
        
        std::vector<std::vector<Point>> clusters;
        
        int n = positions.size();
        
        for(int i=0; i<n; i++){
            if(used[i]) continue;
            
            std::vector<Point> cluster;
            std::priority_queue<std::pair<long long, int>, std::vector<std::pair<long long, int>>, std::greater<>> q;
            q.push({0, i});
            
            while(cluster.size() < k && !q.empty()){
                auto [_, idx] = q.top();
                q.pop();
                
                if(used[idx]) continue;
                
                cluster.push_back(positions[idx]);
                used[idx] = true;
                
                for(int j=0; j<n; j++){
                    if(used[j]) continue;
                    q.push({(positions[j]-positions[idx]).dist2(), j});
                }
            }
            
            clusters.push_back(cluster);
        }
        
        return clusters;
    }
}  // namespace

unsigned SpawnPositions::init(std::vector<Point> positions,
                               std::vector<std::vector<BotID>> bot_ids) {
    unsigned n = positions.size();
    unsigned k = n / bot_ids.size();
    for (auto &i : bot_ids) {
        if(i.size() != k){
            return 1;
        }
    }

    auto clusters = get_clusters(positions, k);
    
    for(unsigned i=0; i<n/k; i++){
        for(unsigned j=0; j<k; j++){
            data[bot_ids[i][j]] = clusters[i][j];
        }
    }
    
    return 0;
}

Point SpawnPositions::get_position(const BotID bot_id) const {
    return data.at(bot_id);
}