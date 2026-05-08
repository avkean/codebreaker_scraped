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

void recur(int idx, int cur, vector<int>& primelist, vector<int>& nice) {
    if (cur > 1e18) return;
    nice.push_back(cur);
    for (int i = idx; i < primelist.size(); i++) {
        if (cur > (int)(1e18) / primelist[i]) break;
        recur(i, cur * primelist[i], primelist, nice);
    }
}

int bsearch1(int value, vector<int>& nice) {
    int l = 0, r = nice.size() - 1;
    int ans = -1;
    while (l <= r) {
        int mid = (l + r) / 2;
        if (nice[mid] <= value) {
            ans = mid;
            l = mid + 1;
        } else {
            r = mid - 1;
        }
    }
    return ans;
}

int bsearch2(int value, vector<int>& nice) {
    int l = 0, r = nice.size() - 1;
    int ans = -1;
    while (l <= r) {
        int mid = (l + r) / 2;
        if (nice[mid] >= value) {
            ans = mid;
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }
    return ans;
}

void solve() {  
    int q, k;
    cin >> q >> k;
    vector<int> primes = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59};
    vector<int> prime_list1, prime_list2;
    for (auto it : primes) {
        if (it > k) break;
        if (prime_list1.size() < 6) prime_list1.push_back(it);
        else prime_list2.push_back(it);
    }
    vector<int> nice1, nice2;
    recur(0, 1, prime_list1, nice1);
    recur(0, 1, prime_list2, nice2);
    sort(nice1.begin(), nice1.end());
    sort(nice2.begin(), nice2.end());
    for (int i = 0, l, r; i < q; i++) {
        cin >> l >> r;
        int ans = 0;
        for (auto it : nice1) {
            if (it > r) break;
            int leftbound = l / it + (l % it != 0);
            if ((__int128)(it) * (__int128)(leftbound) > 1e18) leftbound = 1e18 + 1;
            int rightbound = r / it;
            if (leftbound <= rightbound) {
                int left = bsearch2(leftbound, nice2);
                int right = bsearch1(rightbound, nice2);
                if (left != -1 && right != -1 && left <= right) {
                    ans += right - left + 1;
                }
            }
        }
        cout << ans << '\n';
    }
}


int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    input2();
    return 0;
}