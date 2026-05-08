#include "cat.h"
#include <bits/stdc++.h>
#define pb push_back
#define All(a) (a).begin(),(a).end()
#define Sz(a) ((int)(a).size())
#define pii pair<int,int>
#define f first
#define s second
#define INF (int)(1e18)
#define MOD (int)(1e9+7)
#define MAXN 500005
#define enl '\n'
#define DB(CODE) cout<<'\t'<<CODE<<'\n';
#define SP <<' '<<
typedef long long ll;
using namespace std;

std::vector<int> select(int n) {
    std::vector<int> ans;
    int req=(int)ceil(n/2.0);
    //
    vector<int> pos[n+1];
    for(int i=1; i<n; i++) pos[ask(0,i)].pb(i);
    //for(int i=0; i<n; i++) {for(auto x: pos[i]) cout << x << ' '; DB(' ')}
    int m=1,r=1;
    while(m<n && Sz(pos[m])>1) m++;
    while(r<n && Sz(pos[r])>0) r++;
    int d=r-m;
    if(req-d<=n/4){
        for(int i=r-1; i>=m; i--) ans.pb(pos[i][0]);
        int prv=pos[m][0];
        for(int i=m-1; i>=r-req; i--){
            ans.pb(pos[i][ask(prv,pos[i][1])==1]);
            prv=ans.back();
        }
    } else{
        vector<int> x[2];
        for(int i=1; 2*i-1<req; i++){
            int c=(ask(pos[1][0],pos[i][0])==i+1);
            x[0].pb(pos[i][!c]);
            x[1].pb(pos[i][c]);
        }
        reverse(All(x[0]));
        for(auto y: x[0]) ans.pb(y);
        ans.pb(0);
        for(auto y: x[1]) ans.pb(y);
    }
    return ans;
}

