#pragma once

#include <expected>
#include <map>
#include <new>

#include "helper_classes.h"
#include "point.h"

class BotPositions {
   private:
    std::size_t width;
    std::size_t height;
    std::map<Point, std::pair<BotID, PlayerID>> data;

   public:
    BotPositions(unsigned w, unsigned h) : width(w), height(h) {}
    bool contains_bot(const Point& p) const {
        return data.find(p) != data.end();
    }
    std::expected<BotID, unsigned> get_bot(const Point& p) const {
        auto it = data.find(p);
        if (it == data.end()) return std::unexpected(1);
        return it->second.first;
    }

    std::expected<PlayerID, unsigned> get_owner(const Point& p) const {
        auto it = data.find(p);
        if (it == data.end()) return std::unexpected(1);
        return it->second.second;
    }

    void add(const Point& p, BotID bot, PlayerID player) { data[p] = {bot, player}; }

    void remove(const Point& p) { data.erase(p); }
    
    void clear_rect(const Point& left_top, const Point& right_bottom) {
        for (int x = left_top.x; x <= right_bottom.x; x++) {
            for (int y = left_top.y; y <= right_bottom.y; y++) {
                data.erase(Point(x, y));
            }
        }
    }
    
    void fill_rect(const Point& left_top, const Point& right_bottom, BotID bot, PlayerID player) {
        for (int x = left_top.x; x <= right_bottom.x; x++) {
            for (int y = left_top.y; y <= right_bottom.y; y++) {
                data[Point(x, y)] = {bot, player};
            }
        }
    }
};