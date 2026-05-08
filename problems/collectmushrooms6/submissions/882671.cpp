#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int R, C, D, K;
    cin >> R >> C >> D >> K;

    // Use a 1D vector to represent a 2D grid for memory efficiency
    // We use R+2 and C+2 to handle the boundaries of the difference array
    vector<vector<int>> diff(R + 2, vector<int>(C + 2, 0));
    vector<pair<int, int>> mushrooms;

    for (int i = 1; i <= R; i++) {
        string row;
        cin >> row;
        for (int j = 1; j <= C; j++) {
            if (row[j - 1] == 'S') {
                // Determine the boundaries of the sprinkler's range
                int r1 = max(1, i - D);
                int r2 = min(R, i + D);
                int c1 = max(1, j - D);
                int c2 = min(C, j + D);

                // Apply 2D difference array updates
                diff[r1][c1]++;
                diff[r1][c2 + 1]--;
                diff[r2 + 1][c1]--;
                diff[r2 + 1][c2 + 1]++;
            } else if (row[j - 1] == 'M') {
                mushrooms.push_back({i, j});
            }
        }
    }

    // Convert difference array to 2D prefix sum array
    // The value at (i, j) now equals the number of sprinklers watering it
    for (int i = 1; i <= R; i++) {
        for (int j = 1; j <= C; j++) {
            diff[i][j] += diff[i - 1][j] + diff[i][j - 1] - diff[i - 1][j - 1];
        }
    }

    int harvestable = 0;
    for (auto& m : mushrooms) {
        if (diff[m.first][m.second] >= K) {
            harvestable++;
        }
    }

    cout << harvestable << endl;

    return 0;
}
