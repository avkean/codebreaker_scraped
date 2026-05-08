#include<bits/stdc++.h>
#define int long long
using namespace std;
int m = 1e9+7;
signed main(){
    int n;
    cin>>n;
    vector<int> n1;
    n1.assign(n,0);


    char c1='s';
    int j1 = 0;
    n1[0]=1;

    for (int i = 0;i<n-1;i++){
        char c;
        cin>>c;
        if (c=='s'){
            for (int j = n-2;j>=0;j--){
                n1[j] = n1[j+1]+n1[j];
				n1[j] = n1[j]%m;
            }
        }
        else if (c=='f'){
            for (int j = n-1;j>0;j--) {n1[j] = n1[j-1];}
            n1[0] = 0;
  
        }
        c1 = c;

    }
    int ans = 0;
    for (int i = 0;i<n;i++) {ans+=n1[i];ans=ans%m;}
    cout<<ans;

    return 0;
}
