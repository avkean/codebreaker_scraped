#include <bits/stdc++.h>
using namespace std;

// parent[i] = next vacant floor to try (going down, with wrap)
// Floors 1..n; index 0 represents "below floor 1" = floor n (wraparound)
vector<int> parent;

int find(int x) {
    if (parent[x] == x) return x;
    return parent[x] = find(parent[x]);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n, c;
    cin >> n >> c;
    
    // parent[i] = i means floor i is vacant
    // parent[0] = n (wraparound: below floor 1 goes to floor n)
    parent.resize(n + 1);
    for (int i = 1; i <= n; i++) parent[i] = i;
    parent[0] = n; // wraparound sentinel
    
    while (c--) {
        int x;
        cin >> x;
        
        int floor = find(x);
        cout << floor << "\n";
        
        // Occupy this floor: point it to floor-1 (with wrap)
        int below = (floor == 1) ? 0 : floor - 1;
        parent[floor] = find(below);
    }
    
    return 0;
}