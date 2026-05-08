#include <bits/stdc++.h>
using namespace std;

struct Student {
    int ballot;
    int label;
    
    // Set sorts by ballot number primarily
    bool operator<(const Student& other) const {
        if (ballot != other.ballot) return ballot < other.ballot;
        return label < other.label;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, c;
    if (!(cin >> n >> c)) return 0;

    set<Student> students;
    for (int i = 1; i <= n; ++i) {
        int b;
        cin >> b;
        students.insert({b, i});
    }

    vector<int> picks(c);
    for (int i = 0; i < c; ++i) cin >> picks[i];

    for (int pick : picks) {
        // Find the student with ballot >= pick
        auto it_up = students.lower_bound({pick, -1});
        
        auto chosen = students.end();

        if (it_up == students.end()) {
            // No ballot >= pick, must take the largest available
            chosen = prev(students.end());
        } else if (it_up == students.begin()) {
            // No ballot < pick, must take the smallest available
            chosen = it_up;
        } else {
            auto it_low = prev(it_up);
            int dist_up = abs(it_up->ballot - pick);
            int dist_low = abs(it_low->ballot - pick);

            if (dist_low < dist_up) {
                chosen = it_low;
            } else if (dist_up < dist_low) {
                chosen = it_up;
            } else {
                // TIE-BREAKER: Lower ballot number wins
                chosen = it_low;
            }
        }

        cout << chosen->label << "\n";
        students.erase(chosen); 
    }

    return 0;
}
