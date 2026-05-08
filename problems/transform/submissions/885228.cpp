#include<bits/stdc++.h>
#define int long long
using namespace std;
vector<vector<int> > n1;
signed main(){
    int m,n;
    cin>>m>>n;
    string s;
    cin>>s;
    n1.resize(26);
    for (int i = 0;i<26;i++) {n1[i].assign(26,1e18);n1[i][i] = 0;}
    for (int i = 0;i<n;i++){
        char a,b;
        int c;
        cin>>a>>b>>c;
        n1[(int)a-97][(int)b-97] = min(n1[(int)a-97][(int)b-97],c);

    }
    for (int i = 0;i<26;i++){
        for (int j = 0;j<26;j++){
            for (int k =0;k<26;k++){
                n1[j][k] = min(n1[j][k],n1[j][i]+n1[i][k]);
            }
        }
    }
    int ans = 0;
    bool hi = true;
    for (int i = 0;i<m/2;i++){
        int ans1 = 1e18;
        for (int j = 0;j<26;j++){
            ans1 = min(ans1,n1[(int)s[i]-97][j]+n1[(int)s[m-i-1]-97][j]);
        }
        if (ans1==1e18){
            hi = false;
            break;
        }
        ans+=ans1;
    }
    if (!hi) cout<<-1;
    else cout<<ans;

}
