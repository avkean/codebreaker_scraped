#include <bits/stdc++.h>
// #pragma GCC optimize("Ofast")
// #pragma GCC target("avx,avx2,fma")
// //#pragma GCC optimization ("O2")
// #pragma GCC optimization ("unroll-loops")
using namespace std;

#define int long long
#define ld long double

#define mp make_pair
// #define f first
// #define s second
#define INF 1000000000000000LL
#define MOD 998244353

typedef pair<int, int> pi;
typedef pair<pi, pi> pipi;
typedef pair<int, pipi> ipipi;
typedef pair<int, pi> ipi;
typedef pair<pi, int> pii;
typedef pair<int, char> pic;
typedef pair<pic, int> spec;


int solve()
{
    int n;
    cin >> n;
    vector<int> arr(n), seg(n), ans(n);
    int ma = 0;
    for(int i = 0; i < n; i++) {cin >> arr[i]; ma =  max(ma, arr[i]);}

    int l = 0, r = 0;
    int su = 0;

    while(r < n){
        su += arr[r];
        while(su >= ma and l <= r){
            seg[l] = r;
            su -= arr[l];
            l++;
        }
        r++;
    }
    int saa = l-1;
    while(l < n) {seg[l] = INF; l++;}
    //cout << "D: ";
    //for(int i = 0; i < n; i++ ) cout << seg[i] << " ";
    //cout << endl;
    l = 0, r = 0;
    saa = -INF;
    deque<pi> dq;
    while(r < n){
        while(not dq.empty() and dq.back().first > (seg[r]-r + 1)) dq.pop_back();
        dq.push_back(mp((seg[r]-r + 1), r));
        while(not dq.empty() and seg[dq.front().second] < r){
            //cout << "PP: " << dq.front().second << " " << seg[dq.front().second] << endl;
            if(seg[dq.front().second] < n) saa = dq.front().second;  
            dq.pop_front();
        }
        //cout << saa << " ";
        if(dq.empty()) ans[r] = r-saa;
        else {ans[r] = min(r-saa, dq.front().first - 1);}

        r++;
    }
    //cout << endl;

    int real_ans =0;
    for(int i = 0; i < n; i++) {real_ans += ans[i];}
    //cout << endl;
    return real_ans;
}
signed main()
{

    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t;
    cin >> t;
    // int cnt = 1;
    //t = 1;
    int ans = 0;
    while (t--)
    {
        ans += solve();
    }
    cout << ans << '\n';
}