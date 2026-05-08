#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#include <bits/stdc++.h>
using namespace std;

#define fi first
#define se second
#define pb push_back
#define MP make_pair
#define inf 0x3f3f3f3f
#define pi pair<long long int,long long int>
#define gcd(x,y) __gcd( x, y)
#define ALL(x) x.begin(),x.end()
#define pll pair<long long,long long>
#define debug(x) cerr<<#x<<':'<<x<<endl
#define rep(x,start,end) for(auto x=(start)-((start)>(end));x!=(end)-((start)>(end));((start)<(end)?x++:x--))
#define pub push_back
#define pob pop_back
#define puf push_front
#define pof pop_front
#define lb lower_bound
#define ub upper_bound

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

#define int long long
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
typedef tree<int,null_type,less<int>,rb_tree_tag,tree_order_statistics_node_update> ordered_set;
typedef tree<ll,null_type,less<ll>,rb_tree_tag,tree_order_statistics_node_update> ordered_set_ll;

mt19937 rng(chrono::system_clock::now().time_since_epoch().count());

const int MAXN = 300005;
const int MAXH = 300005;
const int B = 80; // Optimized block size for cache locality and instruction balance

struct Minion {
    int a, h;
};

Minion minions[MAXN];
int n, q;
ll small_ans[B + 1]; // Current damage sum for each A <= B
ll bit[MAXH];        // Fenwick tree for 'a' values indexed by 'h'

// 1D Flattened table for cache-friendly access: index = h * (B + 1) + j
// Using int because h can be up to 300,000
vector<int> ceil_table; 

// BIT Functions
inline void add_bit(int idx, int val) {
    for (; idx < MAXH; idx += idx & -idx)
        bit[idx] += val;
}

inline ll query_bit(int idx) {
    ll sum = 0;
    for (; idx > 0; idx -= idx & -idx)
        sum += bit[idx];
    return sum;
}

inline ll query_range(int l, int r) {
    if (l > r) return 0;
    if (r >= MAXH) r = MAXH - 1;
    return query_bit(r) - query_bit(l - 1);
}

// Calculate total damage for a large A using harmonic series approach
// Complexity: O(MAXH/A * log MAXH)
ll calc_large_damage(int A) {
    ll total = 0;
    // Iterate ranges [1, A], [A+1, 2A], [2A+1, 3A]...
    // In range [(c-1)A + 1, cA], the ceil(h/A) value is c.
    for (int c = 1; ; ++c) {
        int l = (c - 1) * A + 1;
        if (l >= MAXH) break;
        int r = c * A;
        
        ll sum_a = query_range(l, r);
        if (sum_a > 0) total += sum_a * c;
        
        if (r >= MAXH - 1) break;
    }
    return total;
}

void solve() {
    if (!(cin >> n >> q)) return;

    int max_h_input = 0;
    for (int i = 1; i <= n; ++i) {
        cin >> minions[i].a >> minions[i].h;
        if (minions[i].h > max_h_input) max_h_input = minions[i].h;
    }

    // Precompute ceil table
    // Size is approx 300,000 * 80 * 4 bytes ~= 96 MB
    // This fits easily in the 1024 MB limit
    ceil_table.resize((max_h_input + 1) * (B + 1));
    for (int h = 1; h <= max_h_input; ++h) {
        int base = h * (B + 1);
        for (int j = 1; j <= B; ++j) {
            // (h + j - 1) / j is fast integer ceil division
            ceil_table[base + j] = (h + j - 1) / j;
        }
    }

    int k = 0; // Pointer to number of minions deployed
    int cur_large_A = -1;
    ll cur_large_dmg = 0;

    // Process queries (guaranteed non-decreasing A and H)
    for (int i = 0; i < q; ++i) {
        int A;
        ll H;
        cin >> A >> H;

        ll current_dmg = 0;

        // Determine current damage
        if (A <= B) {
            current_dmg = small_ans[A];
        } else {
            // If A changed, recompute damage for large A
            if (A != cur_large_A) {
                cur_large_A = A;
                cur_large_dmg = calc_large_damage(A);
            }
            current_dmg = cur_large_dmg;
        }

        // Add minions if damage is insufficient
        bool possible = true;
        while (current_dmg < H) {
            if (k == n) {
                possible = false;
                break;
            }
            k++;
            int a = minions[k].a;
            int h = minions[k].h;

            // Update small answers (vectorized loop)
            int base = h * (B + 1);
            for (int j = 1; j <= B; ++j) {
                small_ans[j] += (ll)a * ceil_table[base + j];
            }

            // Update BIT for large queries
            add_bit(h, a);

            // Incrementally update current large damage view if active
            if (A <= B) {
                current_dmg = small_ans[A];
            } else {
                // For large A, calculate the contribution of the NEW minion only
                int contribution = (h + A - 1) / A;
                cur_large_dmg += (ll)a * contribution;
                current_dmg = cur_large_dmg;
            }
        }

        if (possible) cout << k << "\n";
        else cout << "-1\n";
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    ll tc = 1;
    for (ll q = 0; q < tc; q++) { solve(); }
}