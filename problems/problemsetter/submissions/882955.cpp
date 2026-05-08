#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Contest {
    int m, s;
};

bool compareContests(const Contest& a, const Contest& b) {
    return a.m < b.m;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int c, p;
    if (!(cin >> c >> p)) return 0;

    vector<Contest> contests(c);
    for (int i = 0; i < c; i++) {
        cin >> contests[i].m >> contests[i].s;
    }

    // Sort contests by minimum quality requirement
    sort(contests.begin(), contests.end(), compareContests);

    // Create a prefix maximum of satisfaction scores
    // best_s[i] will store the max satisfaction possible for quality >= contests[i].m
    vector<int> best_s(c);
    int current_max = 0;
    for (int i = 0; i < c; i++) {
        current_max = max(current_max, contests[i].s);
        best_s[i] = current_max;
    }

    long long total_satisfaction = 0;
    for (int j = 0; j < p; j++) {
        int q, d;
        cin >> q >> d;

        // Find the range of contests this problem can enter (m[i] <= q)
        // upper_bound finds the first contest with m > q, then we take the one before it
        auto it = upper_bound(contests.begin(), contests.end(), Contest{q, 0}, compareContests);
        
        if (it != contests.begin()) {
            int idx = distance(contests.begin(), it) - 1;
            int max_possible_s = best_s[idx];
            
            if (max_possible_s > d) {
                total_satisfaction += (max_possible_s - d);
            }
        }
    }

    cout << total_satisfaction << endl;

    return 0;
}
