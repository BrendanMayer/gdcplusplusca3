#pragma once
#include <vector>
#include <queue>
#include <utility>
#include <optional>
#include <unordered_map>
#include <SFML/System/Vector2.hpp>
namespace craftlib{
    struct Grid{
        int w;
        int h;
        std::vector<int> cells;
        bool passable(int x,int y) const;
        std::optional<std::vector<sf::Vector2i>> bfs(sf::Vector2i s,sf::Vector2i g) const;
    };
}
