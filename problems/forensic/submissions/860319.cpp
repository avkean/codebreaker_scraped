#include <bits/stdc++.h>
using namespace std;
const int N=2e4+5;

int n,a[N],len[N];

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> n;
    for(int i=0;i<n;i++) cin >> a[i];
    memset(len,-1,sizeof(len));
    for(int i=0;i<n;i++){
        if(len[i]!=-1) continue;
        int x=i;
        vector <int> path;
        unordered_map <int,int> pos;
        pos.reserve(32);
        while(true){
            if(x==-1){
                int cur=0;
                for(int k=path.size()-1;k>=0;k--){
                    cur++;
                    len[path[k]]=cur;
                }
                break;
            }
            if(len[x]!=-1){
                if(len[x]==0) for(int node:path) len[node]=0;
                else{
                    int cur=len[x];
                    for(int k=path.size()-1;k>=0;k--){
                        cur++;
                        len[path[k]]=cur;
                    }
                }
                break;
            }
            auto it=pos.find(x);
            if(it!=pos.end()){
                for(int node:path) len[node]=0;
                break;
            }
            pos[x]=path.size();
            path.push_back(x);
            x=a[x];
        }
    }
    vector <int> prefix;
    vector <int> prefix_pos(n,-1);
    int cur=0;
    while(cur!=-1 && prefix_pos[cur]==-1){
        prefix_pos[cur]=prefix.size();
        prefix.push_back(cur);
        cur=a[cur];
    }
    int m=prefix.size();
    vector <int> hitpos(n,-1);
    for(int v=0;v<n;v++){
        if(len[v]<=0){
            hitpos[v]=-2;
            continue;
        }
    }
    for(int v=0;v<n;v++){
        if(len[v]<=0) continue;
        if(hitpos[v]!=-1) continue;
        int x=v;
        vector <int> path;
        while(true){
            if(x==-1){
                int h=m;
                for(int node:path) hitpos[node]=h;
                break;
            }
            if(hitpos[x]!=-1){
                int h=hitpos[x];
                for(int node:path) hitpos[node]=h;
                break;
            }
            if(prefix_pos[x]!=-1){
                int h=prefix_pos[x];
                for(int node:path) hitpos[node]=h;
                hitpos[x]=h;
                break;
            }
            path.push_back(x);
            x=a[x];
        }
    }
    vector <int> bestofhitpos(m+1,0);
    for(int v=0;v<n;v++){
        if(len[v]>0){
            int h=hitpos[v];
            if(h<0) continue;
            if(h>m) h=m;
            bestofhitpos[h]=max(bestofhitpos[h],len[v]);
        }
    }
    vector <int> suffixmax(m+1,0);
    for(int t=m-1;t>=0;t--) suffixmax[t]=max(suffixmax[t+1],bestofhitpos[t+1]);
    int ans=0;
    for(int t=0;t<m;t++){
        int cand=(t+1)+suffixmax[t];
        ans=max(ans,cand);
    }
    if(m==0) ans=0;
    cout << ans;
}   