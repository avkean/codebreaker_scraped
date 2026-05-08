// #pragma GC optimize("O3,unroll-loops")
// #pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#include <iostream>
#include <algorithm>
#include <vector>
#include <utility>
#include <unordered_set>
#include <unordered_map>
#include <random>
#include <chrono>
#include <climits>
#include <queue>
#include <stack>
#include <string>
#include <cmath>
#include <map>
#include <set>
#include <deque>
#include <bitset>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <functional>
#include <numeric>
#include <cassert>
#include <cstring>
using namespace std;
#define int long long
#define maxn 100007
#define inf LLONG_MAX / 20
#define REP(i, n) for(int i = 0;i < n;i++)
#define pi pair<int, int>
#define vi vector<int>
#define fi first
#define se second
#define mp make_pair
#define input1() int t; cin >> t; while(t--) solve()
#define input2() solve()
#define mod 1000000007
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
int N,M; 



int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int n; cin >> n;
    int arr[n]; REP(i, n) cin >> arr[i];
    int l = 0, r = 1e9, ans = 0;    
    while(l <= r) {
        int mid = (l + r) / 2; int gay[n]; REP(i, n) gay[i] = arr[i];
        bool b = true;
        for(int i = n-1;i>=2;i--) {
            if(gay[i] < mid) {b = false; break;}
            else {
                int t = min(arr[i], gay[i] - mid);
                t /= 3; gay[i] -= t*3; gay[i-1] += t; gay[i-2] += t*2;
            }
        }
        if(gay[0] >= mid && gay[1] >= mid && b) {ans = mid; l = mid + 1;}
        else r = mid - 1;
    }
    cout<<ans;
    return 0;
}   