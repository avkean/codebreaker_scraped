#include <bits/stdc++.h>

using namespace std;

const int mxN =300000, mod=1e9+7;

long long n, arr[mxN], seg[4*mxN], suffMn[mxN], curr=0;
int lastL[mxN];

long long dp[mxN];

stack<int> st;



void upd(int node, int l, int r, int p, long long val){
    if(l == r && l == p){
        seg[node]=val;
        return;
    }
    int mid = (l+r)/2;
    if(p<=mid){
        upd(2*node+1,l,mid,p,val);
    }
    else{
        upd(2*node+2,mid+1,r,p,val);
    }
    seg[node] = (seg[2*node+1] + seg[2*node+2])%mod;

}


long long qry(int node, int l, int r, int lo, int hi){
    if(lo <= l && hi >= r){
        return seg[node]%mod;
    }
    if(lo > r || hi < l){
        return 0;
    }
    int mid = (l+r)/2;
    return (qry(2*node+1,l,mid,lo,hi) + qry(2*node+2,mid+1,r,lo,hi))%mod;
}






void solve() {
   cin >> n;
   for(int i=0;i<n;++i) cin >> arr[i];

   // compute lastL
   lastL[0]=-1;
   st.push(0);
   for(int i=1;i<n;++i){
    while(st.size()&&arr[i]<arr[st.top()]){
        st.pop();
    }
    if(!st.size()){
        lastL[i]=-1;
    }
    else{
        lastL[i]=st.top();
    }
    st.push(i);
   }

   while(st.size()) st.pop();

   // compute suffMn
   suffMn[n-1]=arr[n-1];
   for(int i=n-2;i>=0;--i){
    suffMn[i] = min(suffMn[i+1],arr[i]);
   }



   dp[0]=1;
   upd(0,0,n-1,0,dp[0]);
   st.push(0);
   curr += dp[0];
   for(int i=1;i<n;++i){

        while(st.size()&&lastL[i]<st.top()){
            curr = (curr - dp[st.top()] + mod)%mod;
            st.pop();
        }
        dp[i] = (qry(0,0,n-1,lastL[i]+1,i-1) + curr + (lastL[i] == -1) )%mod;


    upd(0,0,n-1,i,dp[i]);
    st.push(i);
    curr = (curr+dp[i])%mod;
   }

   long long ans=dp[n-1];
   for(int i=0;i<n-1;++i){

    if(arr[i] < suffMn[i+1]){

        ans = (ans+dp[i])%mod;
    }
   }

   //for(int i=0;i<n;++i) cout<< dp[i] << " ";



   cout << ans;



}



int main() {

    ios_base::sync_with_stdio(0);

    cin.tie(0);
    solve();
    return 0;

}
