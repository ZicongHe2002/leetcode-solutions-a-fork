#include "../../cpp/p0200_number_of_islands.cpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

using Grid = std::vector<std::vector<char>>;

void exact(Grid grid, int expected) {
    const auto before = grid;
    assert(Solution().numIslands(grid) == expected);
    assert(grid == before);
}

Grid rows(std::initializer_list<std::string> lines) {
    Grid grid;
    for (const auto& line : lines) grid.emplace_back(line.begin(), line.end());
    return grid;
}

// Small-grid oracle: union every undirected land edge, no flood fill.
int unionOracle(const Grid& grid) {
    const int height = static_cast<int>(grid.size());
    const int width = static_cast<int>(grid[0].size());
    std::vector<int> parent(height * width);
    std::iota(parent.begin(), parent.end(), 0);
    auto root = [&](int node) {
        while (parent[node] != node) node = parent[node];
        return node;
    };
    int count = 0;
    for (int r = 0; r < height; ++r) {
        for (int c = 0; c < width; ++c) count += grid[r][c] == '1';
    }
    for (int r = 0; r < height; ++r) {
        for (int c = 0; c < width; ++c) {
            if (grid[r][c] != '1') continue;
            for (int direction = 0; direction < 2; ++direction) {
                const int nr = r + (direction == 0);
                const int nc = c + (direction == 1);
                if (nr >= height || nc >= width || grid[nr][nc] != '1') continue;
                const int a = root(r * width + c), b = root(nr * width + nc);
                if (a != b) {
                    parent[b] = a;
                    --count;
                }
            }
        }
    }
    return count;
}

void checkAllSmallGrids() {
    int checked = 0;
    for (int height = 1; height <= 3; ++height) {
        for (int width = 1; width <= 4; ++width) {
            for (int mask = 0; mask < (1 << (height * width)); ++mask) {
                Grid grid(height, std::vector<char>(width, '0'));
                for (int pos = 0; pos < height * width; ++pos) {
                    if (mask & (1 << pos)) grid[pos / width][pos % width] = '1';
                }
                exact(grid, unionOracle(grid));
                ++checked;
            }
        }
    }
    assert(checked == 5050);
}

void checkLiteralIslands() {
    exact(rows({"1"}), 1);
    exact(rows({"0"}), 0);
    exact(rows({"10", "01"}), 2);
    exact(rows({"11", "11"}), 1);
    exact(rows({"10101"}), 3);
    exact(rows({"1", "0", "1", "1", "0"}), 2);
    exact(rows({"111", "101", "111"}), 1);
    exact(rows({"1100", "0101", "0011"}), 2);
    exact(rows({"101", "010", "101"}), 5);
}

void checkMaximumGrids() {
    exact(Grid(300, std::vector<char>(300, '0')), 0);
    exact(Grid(300, std::vector<char>(300, '1')), 1);
    Grid checker(300, std::vector<char>(300, '0'));
    Grid stripes = checker, snake = checker;
    for (int r = 0; r < 300; ++r) {
        for (int c = 0; c < 300; ++c) {
            if ((r + c) % 2 == 0) checker[r][c] = '1';
            if (r % 2 == 0) stripes[r][c] = snake[r][c] = '1';
        }
        if (r % 2 == 1) snake[r][(r / 2) % 2 == 0 ? 299 : 0] = '1';
    }
    exact(checker, 45000);
    exact(stripes, 150);
    exact(snake, 1);
}

int main() {
    checkLiteralIslands();
    checkAllSmallGrids();
    checkMaximumGrids();
    std::cout << "5050 grids matched union-find oracle; 9 literal and 5 maximum-size cases passed; input grid unchanged\n";
}
