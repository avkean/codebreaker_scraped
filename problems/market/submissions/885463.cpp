#include "market.h"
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
#define int long long
typedef long long ll;
using namespace std;

int n,k;
vector<int> a,prf;

void init(signed N, std::vector<signed> X){
    n=N,k=Sz(X);
    vector<int> x(k);
    for(int i=0; i<k; i++) x[i]=X[i];
    sort(All(x));
    if(!k) a.pb(n);
    if(k && x[0]>1) a.pb(x[0]-1);
    if(k && x[k-1]<n) a.pb(n-x[k-1]);
    for(int i=0; i<k-1; i++){
        int sz=x[i+1]-x[i]-1;
        if(sz>=1) a.pb(ceil((sz+1)/2.0));
        if(sz>=2) a.pb(sz-ceil((sz+1)/2.0));
    }
    sort(All(a),greater<int>());
    prf.resize(Sz(a));
    if(Sz(a)>0) prf[0]=a[0];
    for(int i=1; i<Sz(a); i++) prf[i]=prf[i-1]+a[i];
}

long long expected_profit(signed W){
    int w=W;
    int l=0,m,r=Sz(a)-1,idx=-1;
    while(l<=r){
        m=(l+r)/2;
        if(w*a[m]>n){
            idx=m;
            l=m+1;
        } else r=m-1;
    }
    return (idx!=-1)?(prf[idx]*w/n-(idx+1)):0;
}
