#include<bits/stdc++.h>
#define ll long long
using namespace std;
int main(){ios_base::sync_with_stdio(0);cin.tie(NULL);cout.tie(NULL);
int t,n,c,w;cin>>t>>n>>c>>w;int d=t+n+c-w;if(d<0||d>w)cout<<"NO";else cout<<"YES";
}