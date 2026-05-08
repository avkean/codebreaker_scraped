#include <bits/stdc++.h>
using namespace std;
#define int long long 
#define pii pair <int,int> 
const int N=1e6+5;
const int INF=1e18;

int n,cnt,mx,pre,dp[N],a[N],p[N],ans;
double range[N];
stack <int> st;
pii line[N];

double intersect(pii a,pii b){
    return (double)(b.second-a.second)/(a.first-b.first);
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> n;
    range[0]=-INF,range[1]=INF;
    for(int i=1;i<=n;i++){
        cin >> a[i];
        if(mx<a[i]){
            mx=a[i];
            dp[i]=INF;
            line[i]={n-i+1,dp[pre]};
            while(!st.empty() && intersect(line[i],line[st.top()])<range[cnt]){
                st.pop();
                cnt--;
            }
            if(!st.empty()){
                range[++cnt]=intersect(line[i],line[st.top()]);
                range[cnt+1]=INF;
            }
            st.push(p[cnt]=i);
            int pos=upper_bound(range,range+cnt+1,a[i])-range-1;
            ans=dp[i]=min(dp[i],line[p[pos]].first*a[i]+line[p[pos]].second);
            pre=i;
        }
    }
    cout << ans;
}