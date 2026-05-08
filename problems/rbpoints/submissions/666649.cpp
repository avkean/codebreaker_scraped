#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define f first
#define s second

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin>>n;
    pair<int,int> r[n],b[n];
    for(int i=0;i<n;i++)cin>>r[i].f>>r[i].s;
    for(int i=0;i<n;i++)cin>>b[i].f>>b[i].s;
    sort(r,r+n);
    sort(b,b+n);
    
    multiset<int> ys;
    int j=0, ans=0;
    for(int i=0;i<n;i++){
        while(j<n && r[j].f < b[i].f){
            ys.insert(r[j].s);
            j++;
        }
        auto it = ys.lower_bound(b[i].s);
        if(it != ys.begin()){
            it--;
            ys.erase(it);
            ans++;
        }
    }
    cout << ans << '\n';
    return 0;
}
