#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct BIT {
    int n;
    vector<ll> tree;
    BIT(int n) : n(n), tree(n + 1, 0) {}
    void update(int i, ll val = 1) {
        for (; i <= n; i += i & -i) tree[i] += val;
    }
    ll query(int i) {
        ll s = 0;
        for (; i > 0; i -= i & -i) s += tree[i];
        return s;
    }
    // count of elements strictly less than rank r (1-indexed ranks)
    ll queryLess(int r) {
        return r <= 1 ? 0 : query(r - 1);
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n;
    cin >> n;
    vector<ll> H(n);
    for (int i = 0; i < n; i++) cin >> H[i];
    
    // Coordinate compression
    vector<ll> sorted = H;
    sort(sorted.begin(), sorted.end());
    sorted.erase(unique(sorted.begin(), sorted.end()), sorted.end());
    int m = sorted.size();
    
    // rank[i] = 1-indexed rank of H[i]
    vector<int> rank_(n);
    for (int i = 0; i < n; i++)
        rank_[i] = lower_bound(sorted.begin(), sorted.end(), H[i]) - sorted.begin() + 1;
    
    // Compute left[y] = # x < y with H[x] < H[y]
    vector<ll> left_(n, 0), right_(n, 0);
    {
        BIT bit(m);
        for (int y = 0; y < n; y++) {
            left_[y] = bit.queryLess(rank_[y]);
            bit.update(rank_[y]);
        }
    }
    
    // Compute right[y] = # z > y with H[z] < H[y]
    {
        BIT bit(m);
        for (int y = n - 1; y >= 0; y--) {
            right_[y] = bit.queryLess(rank_[y]);
            bit.update(rank_[y]);
        }
    }
    
    ll ans = 0;
    for (int y = 1; y < n - 1; y++)
        ans += left_[y] * right_[y];
    
    cout << ans << "\n";
    return 0;
}