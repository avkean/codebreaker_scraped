#include <iostream>
#include <vector>

using namespace std;

// Global arrays for large N, H constraints
int hole_counts[2000005];
int freq[2000005];

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, h;
    if (!(cin >> n >> h)) return 0;

    int current_max = 0;
    // Initially, all h holes have 0 pigeons
    freq[0] = h;

    for (int i = 0; i < n; i++) {
        int type, p_id;
        cin >> type >> p_id;
        int hole_idx = p_id % h;

        if (type == 1) { // Entry
            int old_c = hole_counts[hole_idx];
            freq[old_c]--;
            
            hole_counts[hole_idx]++;
            int new_c = hole_counts[hole_idx];
            freq[new_c]++;

            if (new_c > current_max) {
                current_max = new_c;
            }
        } else { // Leaving
            int old_c = hole_counts[hole_idx];
            freq[old_c]--;

            hole_counts[hole_idx]--;
            int new_c = hole_counts[hole_idx];
            freq[new_c]++;

            // If no holes have the current_max amount anymore, decrease it
            if (freq[current_max] == 0) {
                current_max--;
            }
        }
        cout << current_max << "\n";
    }

    return 0;
}
