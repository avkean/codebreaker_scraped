// #pragma GC optimize("03,unroll-loops")
// #pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define maxn 200007
#define inf LLONG_MAX/20
#define pi pair<int, int>
#define mp make_pair
#define input1() int t; cin >> t; while(t--) solve()
#define input2() solve()
#define mod 1000000007
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

/*
fix the size of the answer be k
let us have a set i of the indices that are chosen
we can see that every number in the chosen subsequence satisfies this condition
a[i1] >= k - 1 && b[i1] >= 0
a[i2] >= k - 2 && b[i2] >= 1
a[i3] >= k - 3 && b[i3] >= 2
and so on...
and because *every* element in this chosen subsequence must satisify this
we can greedily choose the elements by choosing the first one that satisfies
we can check the validity with this
if k is valid then k - 1 is valid, hence this is also monotonous
hence we can also bsta this 
*/

int n;
int a[maxn], b[maxn];

bool check(int mid) {
    int idx = 0;
    for (int i = 0; i < mid; i++) {
        while (idx < n) {
            if (a[idx] >= mid - (i + 1) && b[idx] >= i) {
                break;
            }
            idx++;
        }
        if (idx >= n) return false;
        idx++;
    }
    return true;
}

void solve() {
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> a[i] >> b[i];
    }
    int l = 1, r = n;
    int ans = 1;
    while (l <= r) {
        int mid = (l + r) / 2;
        if (check(mid)) {
            ans = mid;
            l = mid + 1;
        } else {
            r = mid - 1;
        }
    }
    cout << ans;
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    input2();
    return 0;
}