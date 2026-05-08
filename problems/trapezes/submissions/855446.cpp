#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MAXN = 2005;

int N, L, T, a[MAXN];

bool check(int D, int K){
    //cout << "Checking " << D << ' ' << K << endl;
    int lim = D, idx = 0, cnt = 0;
    while((L > lim) && (idx < N)){
        if(a[idx+1] > a[idx]+D) return false;
        if(a[idx+1] > lim){
            cnt ++; lim = a[idx]+D;
        }
        idx ++;
    }
    //cout << ((cnt <= K && L <= lim)? "YES" : "NO") << endl;
    return (cnt <= K && L <= lim);
}

signed main(){
    ios::sync_with_stdio();
    cin.tie(0);
    
    cin >> N >> L >> T;
    for(int i = 0; i < N; i ++)
        cin >> a[i];
    int ans = 1e18; a[N] = L;
    for(int i = 0; i <= N; i ++){
        int l = 0, r = L, cur = 1e9;
        while(l <= r){
            int m = (l+r) / 2;
            if(check(m, i)){
                r = m-1;
                cur = m;
            } else l = m+1;
        }
        ans = min(ans, cur + i*T - 1);
    }
    cout << max(0ll,ans);
}