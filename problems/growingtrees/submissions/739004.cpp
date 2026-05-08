#include <bits/stdc++.h>
#define debug(x) if(dbg) cout << #x << " is " << x << endl;
#define int long long 
const int MOD = 1e9 + 7;
using namespace std;
const int maxN = 1e5 + 15;
const int INF = 1e18;
const int beeg = 1e9;
bool dbg = false;
int fw[maxN];
    int N, M;
void upd(int x, int v){
    x++;
    for(;x<maxN;x+=(x&(-x))) fw[x] += v;
}
int qry(int x){
    x++;
    int res = 0;
    for(;x>0;x-=(x&(-x))) res += fw[x];
    return res;
}
int findfirst(int x){
    //first >= x;
    int l = 0;
    int r = N;
    while(r > l){
        int m = (l + r) >> 1;
        if(qry(m) >= x) r = m;
        else l = m + 1;
    }
    return l;
}
main(){
    cin >> N >> M;
    upd(N, INF);
    vector<int> H;
    for(int i=0;i<N;i++){
        int x;
        cin >> x;
        H.push_back(x);
    }    
    sort(H.begin(), H.end());
    int prev = 0;
    for(int i=0;i<N;i++){
        upd(i, H[i] - prev);
        prev = H[i];
    }
    for(int i=0;i<M;i++){
        if(dbg){
            for(int i=0;i<N;i++) cout << qry(i) << " ";
            cout << '\n';
        }
        char x;
        cin >> x;
        if(x == 'F'){
            int c, h;
            cin >> c >> h;
            int idx = findfirst(h);
            if(idx + c >= N){
                upd(idx, 1);
                continue;
            }
            int eidx = idx + c - 1;
            int val = qry(eidx);
            int s1 = idx;
            int e1 = findfirst(val) - 1;
            int l2 = eidx - e1;
            debug(l2)
            int e2 = findfirst(val+1) - 1;
            int s2 = e2 - l2 + 1;
            debug(s1)
            debug(e1)
            debug(s2)
            debug(e2)
            upd(s1, 1);
            upd(s2, 1);
            upd(e1+1, -1);
            upd(e2+1, -1);
        }  
        else{
            int mini, maxi;
            cin >> mini >> maxi;
            cout << findfirst(maxi+1) - findfirst(mini) << '\n';
        }
    }
}