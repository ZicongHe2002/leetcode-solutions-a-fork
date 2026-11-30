#include <queue>
#include <vector>

class Solution {
public:
    int numIslands(std::vector<std::vector<char>>& grid) {
        const int height = static_cast<int>(grid.size());
        const int width = static_cast<int>(grid[0].size());
        std::vector<char> seen(height * width, 0);
        std::queue<int> pending;
        const int dr[] = {-1, 1, 0, 0};
        const int dc[] = {0, 0, -1, 1};
        int islands = 0;
        for (int start = 0; start < height * width; ++start) {
            if (grid[start / width][start % width] != '1' || seen[start]) continue;
            ++islands;
            seen[start] = 1;
            pending.push(start);
            while (!pending.empty()) {
                const int current = pending.front();
                pending.pop();
                const int row = current / width, column = current % width;
                for (int direction = 0; direction < 4; ++direction) {
                    const int nr = row + dr[direction], nc = column + dc[direction];
                    if (nr < 0 || nr >= height || nc < 0 || nc >= width) continue;
                    const int next = nr * width + nc;
                    if (grid[nr][nc] == '1' && !seen[next]) {
                        seen[next] = 1;
                        pending.push(next);
                    }
                }
            }
        }
        return islands;
    }
};
