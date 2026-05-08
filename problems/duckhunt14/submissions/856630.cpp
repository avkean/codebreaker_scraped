#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int nx = 1e6+5;
int n, m, x, y;
ll cnt;

int main(){
    cin.tie(0)->sync_with_stdio(0);
    cin>>n>>m;
    vector<ll> a(n);
    vector<ll> b(m );
    for(int i=0;i<n;i++) cin>>a[i];
    for(int i=0;i<m;i++) cin>>b[i];
    cin>>x>>y;
    sort(b.begin(), b.end());

    for(int i=0;i<n;i++){
        if(a[i]==0){
            if(x==0) cnt += m; 
            continue;
        }
        ll d1 = (x + a[i] - 1) / a[i];
        ll d2 = y/a[i];
        int it1 = lower_bound(b.begin(), b.end(), d1)-b.begin();
        int it2 = upper_bound(b.begin(), b.end(), d2)-b.begin();
        //cout<<d1<<" "<<d2<<", "<<it1<<"-"<<it2<<" *\n";
        if (it2 >= it1) {
            cnt += (it2 - it1);
        }
        //cnt += (it2-it1) + 1;
    }
    cout<<cnt;
}