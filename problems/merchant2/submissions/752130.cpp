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

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    

    int n,t; cin >> n >> t; int arr[n];
    int b[n]; memset(b, 0, sizeof(b));
    int minn = LLONG_MAX;
    for(int i = 0;i < n;i++) {
        cin >> arr[i];
        minn = min(minn, arr[i]);
		if(i == 0) b[i] = 0;
		else 
        b[i] = arr[i] - minn;
    }
    sort(b, b+n, greater<int>());  int ans = 0;
    for(auto i : b) if(i == b[0]) ans ++;
    cout<<ans<<"\n";
    return 0;
}