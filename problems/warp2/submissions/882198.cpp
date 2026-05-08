#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
int main(){
    int n,k,q;cin>>n>>k>>q;
    const int INF = 1e9;
    vector<string>v(n+1);
    vector<vector<int>>adj(k, vector<int>(k, INF));
    for(int ii=1;ii<=n;ii++){
        string s;cin>>s;
        v[ii]=s;
        for(int i=0;i<k;i++){
            for(int j=i+1;j<k;j++){
                if((int)s[i]-48 && (int)s[j]-48){
                    adj[i][j]=1;
                    adj[j][i]=1;
                    // cout<<int(s[i])-48<<" "<<int(s[j])-48<<endl;
                }
            }
        }
    }
    for(int m=0;m<k;m++){
        for(int i=0;i<k;i++){
            for(int j=0;j<k;j++){
                if(i==j)adj[i][j]=0;
                adj[i][j] = min(adj[i][j], adj[i][m]+adj[m][j]);
            }
        }
    }

    while(q--){
        int s,e;cin>>s>>e;
        if(s==e)cout<<0;
        else if(stoi(v[s], nullptr, 2) & stoi(v[e], nullptr, 2))cout<<1;
        else{
            string s1=v[s], s2=v[e];
            int ans=INF;
            for(int i=0;i<k;i++){
                for(int j=0;j<k;j++){
                    if(s1[i]=='1' && s2[j]=='1'){
                        ans=min(ans, adj[i][j]+1);
                    }
                }
            }
            if(ans==INF)cout<<-1;
            else cout<<ans;
        }
        cout<<endl;
    }
}
