#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 120005;

ll N,Q,a[maxn];
ll rgt[maxn],lft[maxn];
int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N >> Q;
    for(int i=1;i<=N;i++) cin >> a[i];

    rgt[1] = 1-(a[2]-a[1]);
    lft[N] = 1-(a[N]-a[N-1]);
    for(int i=2;i<N;i++){
        if(a[i]-a[i-1] < a[i+1]-a[i]){
            lft[i] = 1-(a[i]-a[i-1]);
        }
        else{
            rgt[i] = 1-(a[i+1]-a[i]);
        }
    }
    for(int i=2;i<=N;i++){
        lft[i] += lft[i-1];
        rgt[i] += rgt[i-1];
    }

    while(Q--){
        ll x,y;cin >> x >> y;
        if(x<y) cout << a[y]-a[x]+(rgt[y-1]-rgt[x-1]) << '\n';
        else if(y<x) cout << a[x]-a[y]+(lft[x]-lft[y]) << '\n';
    }
}