#include "spawn_positions.h"
#include <iostream>

#include <cassert>
#include <numeric>
#include <queue>

namespace {
std::vector<std::vector<Point>> get_clusters(
    std::vector<Point> positions, std::vector<unsigned> cluster_sizes) {
    std::vector<bool> used(positions.size(), false);

    std::vector<std::vector<Point>> clusters;

    int n = positions.size();

    for (int i = 0; i < n; i++) {
        if (cluster_sizes.size() == clusters.size()) break;

        if (used[i]) continue;

        std::vector<Point> cluster;
        std::priority_queue<std::pair<long long, int>,
                            std::vector<std::pair<long long, int>>,
                            std::greater<>>
            q;
        q.push({0, i});

        while (cluster.size() < cluster_sizes[clusters.size()] && !q.empty()) {
            auto [_, idx] = q.top();
            q.pop();

            if (used[idx]) continue;

            cluster.push_back(positions[idx]);
            used[idx] = true;

            for (int j = 0; j < n; j++) {
                if (used[j]) continue;
                q.push({(positions[j] - positions[idx]).dist2(), j});
            }
        }

        clusters.push_back(cluster);
    }

    return clusters;
}
}  // namespace

unsigned SpawnPositions::init(std::vector<Point> positions,
                              std::vector<std::vector<BotID>> bot_ids) {
    unsigned n_bots = 0;
    std::vector<unsigned> cluster_sizes;
    for (auto bots : bot_ids) {
        n_bots += bots.size();
        cluster_sizes.push_back(bots.size());
    }

    if(n_bots > positions.size()) {
        std::cerr << "FATAL ERROR: There are more bots than spawnpoints.";
        exit(1);
    }

    auto clusters = get_clusters(positions, cluster_sizes);

    for (unsigned i = 0; i < bot_ids.size(); i++) {
        for (unsigned j = 0; j < bot_ids[i].size(); j++) {
            data[bot_ids[i][j]] = clusters[i][j];
        }
    }

    std::cerr << "Spawn positions:" << std::endl;
    for (auto [bot_id, pos] : data) {
        std::cerr << bot_id << " " << pos.x << " " << pos.y << std::endl;
    }

    return 0;
}

Point SpawnPositions::get_position(const BotID bot_id) const {
    return data.at(bot_id);
}