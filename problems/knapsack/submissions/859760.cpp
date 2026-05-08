#include<bits/stdc++.h>
using namespace std;
#define fast ios_base::sync_with_stdio(0) , cin.tie(0) , cout.tie(0)
#define endl '\n'
#define ll long long
#define pll pair<ll,ll>
#define pii pair<int,int>
#define piii tuple<int,int,int>
#define plll tuple <ll,ll,ll>
#define vi vector<int>
#define vl vector<ll>
#define vii vector<pii>
#define vll vector<pll>
#define viii vector<piii>
#define vlll vector<plll>
#define vc vector<char>
#define pb push_back
#define p push
#define db double
#define pdd pair<db,db>
#define qi queue<int>
#define ql queue<ll>
#define qll queue<pll>
#define qii queue<pii>
#define pqci priority_queue<int,vector<int>,greater<int>>
#define pqcl priority_queue<ll,vector<ll>,greater<ll>>
#define pqcpll priority_queue<pll,vector<pll>,greater<pll>>
#define pqcplll priority_queue<plll,vector<plll>,greater<plll>>
#define pqcpdd priority_queue<pdd,vector<pdd>,greater<pdd>>
#define fi first
#define se second
const int maxn=2e5+5;
const ll inf=1e17;
const int mod=1e9+7;
int main(){
    int s,n;
    cin >> s >> n;
    map<int,vii>m;
    for(int i=1;i<=n;i++){
        int v,w,k;
        cin >> v >> w >> k;
        if(w<=s)m[w].pb({v,k});
    }
    vector<vl>dp(m.size()+1,vl(s+1,-1));
    dp[0][0]=0;
    int at=1;
    for(auto[w,v]:m){
        sort(v.begin(),v.end(),greater<pii>());
        for(int i=0;i<=s;i++){
            dp[at][i]=dp[at-1][i];
            ll a=0,b=0,c=0,d=0;
            while((a+1)*w<=i && b<v.size()){
               a++;
               c+=v[b].fi;
               if(dp[at-1][i-a*w]!=-1){
                   dp[at][i]=max(dp[at][i],dp[at-1][i-a*w]+c);
               }
               d++;
               if(d==v[b].second){
                    d=0;
                    b++;
               }
            }
        }
        at++;
    }
    ll ans=0;
   cout<<*max_element(dp.back().begin(),dp.back().end());
}