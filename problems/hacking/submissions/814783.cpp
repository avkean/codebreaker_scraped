#include <bits/stdc++.h>
using namespace std;

int main() 
{ios_base::sync_with_stdio(0);cin.tie(0);
    int n,m; cin>>n>>m;
    
    vector<int> a(n+1),b(n+1);
    while(m--){
      int c; cin>>c;
      if(c == 1){
        int x,y; cin>>x>>y;
        a[x]++;
        b[y]++;
        
      } else if(c == 2){
        int x,y; cin>>x>>y;
        a[x]--;
        b[y]--;
      } else if(c == 3){
        int x; cin>>x;
        cout<<b[x]<<'\n';
      } else{
        int x; cin>>x; cout<<a[x]<<'\n';
      }
    }
    return 0;
}