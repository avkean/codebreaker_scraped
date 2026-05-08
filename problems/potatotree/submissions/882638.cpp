#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Array to track if a fruit type has been seen
bool seen[500005];
int unique_prefixes[500005];
int a[500005];

int main() {
    // Crucial for performance as mentioned in the problem
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int n, q;
    cin >> n >> q;

    vector<int> fruit_types;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        fruit_types.push_back(a[i]);
    }

    // Coordinate Compression to handle Ai up to 10^9
    sort(fruit_types.begin(), fruit_types.end());
    fruit_types.erase(unique(fruit_types.begin(), fruit_types.end()), fruit_types.end());

    int count = 0;
    for (int i = 1; i <= n; i++) {
        // Map original value to its index in sorted unique vector
        int compressed_val = lower_bound(fruit_types.begin(), fruit_types.end(), a[i]) - fruit_types.begin();
        
        if (!seen[compressed_val]) {
            seen[compressed_val] = true;
            count++;
        }
        unique_prefixes[i] = count;
    }

    for (int i = 0; i < q; i++) {
        int l;
        cin >> l;
        cout << unique_prefixes[l] << (i == q - 1 ? "" : " ");
    }
    cout << "\n";

    return 0;
}
