#include <bits/stdc++.h>
#define int long long
using namespace std;

#define ull unsigned long long
#define INF (LLONG_MAX)
#define UINF (ULLONG_MAX)
#define MOD 1000000007
typedef pair<int, int> pi;
typedef pair<pi, int> pii;
typedef pair<int, pi> ipi;
#define mp make_pair

signed main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    
    int n, x, t;
    cin >> n >> x >> t;
    vector<int> arr(n+1);
    int curr = 0, gran = 0;
    int l = 1, r = 0;
    for(int i = 1; i <= n; i++){
        cin >> arr[i];
        if(curr < x){
            curr += arr[i];
            r++;
        }
        gran += arr[i];
    }
    int mi_v = r;
    int mi_t = 1;

    for(int i = 1; i <= t; i++){
        int v,d;
        cin >> v >> d;
        arr[v] += d;
        gran += d;
        if(v <= r) curr += d;
        while(r > 1 and curr-arr[r] >= x){
            r--;
            curr -= arr[r+1];
        }
        if(r < mi_v){
            mi_v = r;
            mi_t = i;
        }
    }
    if(gran < x) cout << "-1 -1" << '\n';
    else cout << mi_v << " " << mi_t << '\n';

    
    
}
