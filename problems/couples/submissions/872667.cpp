#include<bits/stdc++.h>
#define int long long
using namespace std;
vector<pair<int,int> > f1;
vector<pair<int,int> > m1;
vector<vector<int> > dp;
vector<pair<int,int> > n1;
int n,m;
int match(int x, int y){
    if (x<0 or x>=m+n or y<0 or y>=m+n) return 0;
    if (dp[x][y]!=-1) return dp[x][y];
    if (x>=y) return 0;
    if (n1[x].second==1){
        int ans = match(x+1,y);
        for (int i = 0;i<n;i++){
            if (n1[x].first<m1[i].first and n1[y].first>=m1[i].first){
                int a = match(x+1,m1[i].second-1);
                int b = match(m1[i].second+1,y);
                ans = max(ans,a+b+m1[i].first-n1[x].first);
            }
        }
        return dp[x][y] = ans;
    }
    else{
        int ans = match(x+1,y);
        for (int i = 0;i<m;i++){
          
            if (n1[x].first<f1[i].first and n1[y].first>=f1[i].first){
               
                int a = match(x+1,f1[i].second-1);
                int b = match(f1[i].second+1,y);
                ans = max(ans,a+b+f1[i].first-n1[x].first);
            }
        }
     
        return dp[x][y] = ans;
    }
}
signed main(){
    cin>>n>>m;
    m1.resize(n);
    f1.resize(m);
    for (int i = 0;i<n;i++) {cin>>m1[i].first;n1.push_back(make_pair(m1[i].first,0));}
    for (int i = 0;i<m;i++) {cin>>f1[i].first;n1.push_back(make_pair(f1[i].first,1));}
    sort(m1.begin(),m1.end());
    sort(f1.begin(),f1.end());
    sort(n1.begin(),n1.end());

    int m2 = 0;
    int f2 = 0;
    for (int i = 0;i<n+m;i++){
        if (m2!=n and n1[i].first==m1[m2].first) {m1[m2].second=i;m2++;}
        else {f1[f2].second = i;f2++;}
    }

    dp.resize(n+m);
    for (int i = 0;i<n+m;i++){
        dp[i].assign(n+m,-1);
    }
    cout<<match(0,m+n-1);




}