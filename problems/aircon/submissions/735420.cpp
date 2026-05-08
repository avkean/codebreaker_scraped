#include <bits/stdc++.h>
#define int long long 
#define debug(x) if(0) cout << #x << " is " << x << endl;
const int INF = 1e18;
const int MOD = 1e9 + 7;
using namespace std;
const int maxN = 2e5 + 5;
int fw[maxN];
void upd(int x, int v){
    x+=2;
    for(;x<maxN;x+=(x&(-x))){
        fw[x] += v;
    }
}
int qry(int x){
    x+=2;
    int res = 0;
    for(;x>0;x-=(x&(-x))){
        res += fw[x];
    }
    return res;
}
main(){
    memset(fw, 0, sizeof(fw));
    int N;
    cin >> N;
    int lastans = 0;
    for(int i=1;i<2e5;i++){
        upd(i, 1);
    }
    for(int i=0;i<N;i++){
        int l = 0;
        int r = 2e5;
        int T;
        cin >> T;
        while(r > l){
            int m = (l + r + 1) >> 1;
            if(qry(m) < T) l = m;
            else r = m - 1;
        }
        //range add [0, l]
        if(qry(0) < T){
            upd(0, 1);
            upd(l + 1, -1);
        }
        l = 0;
        r = 2e5;
        while(r > l){
            int m = (l + r) >> 1;
            if(qry(m) > T) r = m;
            else l = m + 1;
        }
        //range add [l, 2e5]
        if(qry(2e5) > T){
            upd(l, -1);
        }
        int k;
        cin >> k;
        while(k--){
            int x;
            cin >> x;
            x += lastans;
            x %= (int)1e5 + 1;
            lastans = qry(x);
            cout << lastans << '\n'; 
        }
    }
}