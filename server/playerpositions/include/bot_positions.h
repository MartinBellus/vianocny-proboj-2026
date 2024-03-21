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
    std::map<Point, BotID> data;

   public:
    BotPositions(unsigned w, unsigned h) : width(w), height(h) {}
    bool contains_bot(const Point& p) const {
        return data.find(p) != data.end();
    }
    std::expected<BotID, unsigned> get_bot(const Point& p) const {
        auto it = data.find(p);
        if (it == data.end()) return std::unexpected(1);
        return it->second;
    }

    void add(const Point& p, BotID id) { data[p] = id; }

    void remove(const Point& p) { data.erase(p); }
};