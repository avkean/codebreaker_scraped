#include <iostream>
#include <algorithm>
#include <vector>
#include <map>
#include <set>
#include <climits> 
#include <cstring>
#include <queue>
#include <numeric>
using namespace std;
#define int long long
#define vb vector<bool>
#define fi first
#define fr front
#define se second
#define pb push_back
#define pu push
#define pi pair<int, int>
#define mp map<int, int>
#define pq priority_queue<int>
#define vc vector<char>
#define dq deque<int> 
#define vv vector<int> 
#define endl "\n"
// * - value inside, & - address of a memory; int* a = &x; //they cancel each other out, cout << *a (for value inside)
constexpr int maxn = 1e5 + 10;
constexpr int minn = -1e18;
constexpr int mod1 = 998244353;
constexpr int mod2 = 1000000007;
constexpr int64_t inf = 1e18;
int MAX = 1e7;
#define debug(x) cout << 9

int n,m,c;


bool bsta(int mid, int arr[]) {
    int curr = 0, grp = 1, idx = 0;
    for(int i = 0;i < n;i++) {
        if(i - idx >= c || arr[i] - arr[idx] > mid) {grp ++; idx = i;}
        if(grp > m) return false;
    }
    return true;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    
    cin >> n >> m >> c; int arr[n]; for(int i = 0;i < n;i++) cin >> arr[i];
    sort(arr, arr + n);
    int x = *max_element(arr, arr + n);
    int l = 0, r = x, ans = x;
    while(l <= r) {
        int mid = (l + r) / 2;
        if(bsta(mid, arr)) {ans = mid; r = mid - 1;}
        else l = mid + 1;
    }
    cout << ans << "\n";
    return 0;
}