#include <bits/stdc++.h>
using namespace std;
#define int long long
int q;
int32_t main(){
	ios::sync_with_stdio(0);cin.tie(0);
    cin>>q;
    for(int i=0;i<q;i++){
        int x,y;cin>>x>>y;
        if(y<x){
            cout<<"NO\n";
            continue;
        }
        int cnt=0,c=1;
        while(y||x){
            if(x%2)cnt++;
            if(y%2)cnt--;
            if(cnt<0){
                cout<<"NO\n";
                c=0;
                break;
            }
            y=y>>1;
            x=x>>1;
        }
        if(c)cout<<"YES\n";
    }



}
