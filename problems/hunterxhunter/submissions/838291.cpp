#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int INF = -1e9;
const int MAX_N = 10005;

// DP Arrays
// dp[first_choice_in_cycle][previous_choice][cost]
int dp[2][2][MAX_N];
int new_dp[2][2][MAX_N];
int best[MAX_N];
int new_best[MAX_N];

int T[MAX_N];
int L[MAX_N];
bool vis[MAX_N];

int main() {
    // Optimize standard I/O operations for performance
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N, K;
    if (!(cin >> N >> K)) return 0;

    for (int i = 0; i < N; ++i) {
        cin >> T[i] >> L[i];
    }

    // Identify all independent cycles in the permutation
    vector<vector<int>> cycles;
    for (int i = 0; i < N; ++i) {
        if (!vis[i]) {
            vector<int> cycle;
            int curr = i;
            while (!vis[curr]) {
                vis[curr] = true;
                cycle.push_back(curr);
                curr = T[curr];
            }
            cycles.push_back(cycle);
        }
    }

    // Initialize the global best array
    for (int c = 0; c <= N; ++c) best[c] = INF;
    best[0] = 0;

    int max_c = 0; // Tracks the maximum reachable cost boundary to optimize inner loops

    // Process each cycle independently
    for (const auto& cycle : cycles) {
        int S = cycle.size();

        // 1. Reset cycle DP array
        for (int x0 = 0; x0 < 2; ++x0) {
            for (int last_x = 0; last_x < 2; ++last_x) {
                for (int c = 0; c <= max_c + 2; ++c) {
                    dp[x0][last_x][c] = INF;
                }
            }
        }

        // 2. Base case: The first participant in the cycle (index 0)
        int u = cycle[0];
        for (int c = 0; c <= max_c; ++c) {
            if (best[c] != INF) {
                // Choice 0: Don't pick participant
                dp[0][0][c] = best[c]; 
                
                // Choice 1: Pick participant (base cost +2 badges)
                if (c + 2 <= N) {
                    dp[1][1][c + 2] = best[c] + L[u];
                }
            }
        }

        int cur_max_c = min(N, max_c + 2);

        // 3. DP Transitions: Elements 1 to S-1 of the current cycle
        for (int i = 1; i < S; ++i) {
            int v = cycle[i];
            int next_max_c = min(N, cur_max_c + K + 1);

            for (int x0 = 0; x0 < 2; ++x0) {
                for (int curr_x = 0; curr_x < 2; ++curr_x) {
                    for (int c = 0; c <= next_max_c; ++c) {
                        new_dp[x0][curr_x][c] = INF;
                    }
                }
            }

            for (int x0 = 0; x0 < 2; ++x0) {
                for (int prev_x = 0; prev_x < 2; ++prev_x) {
                    // Branch A: Do not pick current participant (curr_x = 0)
                    for (int c = 0; c <= cur_max_c; ++c) {
                        if (dp[x0][prev_x][c] != INF) {
                            if (dp[x0][prev_x][c] > new_dp[x0][0][c]) {
                                new_dp[x0][0][c] = dp[x0][prev_x][c];
                            }
                        }
                    }
                    
                    // Branch B: Pick current participant (curr_x = 1)
                    // If adjacent participants are picked, they overlap on badge requirements, costing K-1
                    int cost_add = 2 + (K - 1) * prev_x;
                    int val_add = L[v];
                    
                    for (int c = 0; c <= cur_max_c; ++c) {
                        if (dp[x0][prev_x][c] != INF) {
                            int c1 = c + cost_add;
                            if (c1 <= N) {
                                int nval = dp[x0][prev_x][c] + val_add;
                                if (nval > new_dp[x0][1][c1]) {
                                    new_dp[x0][1][c1] = nval;
                                }
                            }
                        }
                    }
                }
            }

            for (int x0 = 0; x0 < 2; ++x0) {
                for (int curr_x = 0; curr_x < 2; ++curr_x) {
                    for (int c = 0; c <= next_max_c; ++c) {
                        dp[x0][curr_x][c] = new_dp[x0][curr_x][c];
                    }
                }
            }
            cur_max_c = next_max_c;
        }

        // 4. Cycle Wrap-around completion
        int next_max_c = min(N, cur_max_c + K - 1);
        for (int c = 0; c <= next_max_c; ++c) new_best[c] = INF;

        for (int x0 = 0; x0 < 2; ++x0) {
            for (int last_x = 0; last_x < 2; ++last_x) {
                // Apply closing adjacent pair constraint if both start and end participants were picked
                int wrap_cost = (K - 1) * x0 * last_x;
                for (int c = 0; c <= cur_max_c; ++c) {
                    if (dp[x0][last_x][c] != INF) {
                        int final_c = c + wrap_cost;
                        if (final_c <= N) {
                            if (dp[x0][last_x][c] > new_best[final_c]) {
                                new_best[final_c] = dp[x0][last_x][c];
                            }
                        }
                    }
                }
            }
        }

        // Update the accumulated global best DP mapping
        max_c = next_max_c;
        for (int c = 0; c <= max_c; ++c) {
            best[c] = new_best[c];
        }
    }

    // 5. Scan best values across all strictly valid combination costs strictly <= N
    int max_attachment = 0;
    for (int c = 0; c <= N; ++c) {
        if (best[c] > max_attachment) {
            max_attachment = best[c];
        }
    }

    cout << max_attachment << "\n";

    return 0;
}