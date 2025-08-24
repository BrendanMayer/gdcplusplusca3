#include "craftlib/Grid.hpp"

#include <queue>
#include <unordered_map>
#include <vector>
#include <optional>
#include <algorithm>

using namespace craftlib;

bool Grid::passable(int x, int y) const {
    if (x < 0 || y < 0 || x >= w || y >= h) return false;
    return cells[y * w + x] == 0;
}

std::optional<std::vector<sf::Vector2i>>
Grid::bfs(sf::Vector2i s, sf::Vector2i g) const {
    std::queue<sf::Vector2i> q;
    std::unordered_map<int, sf::Vector2i> parent;

    auto key = [&](sf::Vector2i v) { return v.y * w + v.x; };

    q.push(s);
    parent[key(s)] = sf::Vector2i(-1, -1);

    const int dirs[4][2]{{1,0},{-1,0},{0,1},{0,-1}};

    while (!q.empty()) {
        auto v = q.front(); q.pop();

        if (v == g) {
            std::vector<sf::Vector2i> path;
            for (auto cur = g; cur.x != -1; cur = parent[key(cur)])
                path.push_back(cur);
            std::reverse(path.begin(), path.end());  // now found
            return path;
        }

        for (auto& d : dirs) {
            sf::Vector2i n(v.x + d[0], v.y + d[1]);
            if (!passable(n.x, n.y)) continue;

            int k = key(n);
            if (parent.find(k) == parent.end()) {
                parent[k] = v;
                q.push(n);
            }
        }
    }
    return std::nullopt;
}
