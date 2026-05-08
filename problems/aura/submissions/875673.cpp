#include<bits/stdc++.h>
#define ll long long
#define ve vector<ll>
using namespace std;
int main(){ios_base::sync_with_stdio(0);cin.tie(NULL);cout.tie(NULL);
ll n,m,c;cin>>n>>m>>c;
if(c==0){cout<<m;return 0;}
ve s(n);for(int i=0;i<n;i++){cin>>s[i];}
sort(s.begin(),s.end());
ve::iterator ip=unique(s.begin(),s.end());s.resize(distance(s.begin(),ip));int h=s[0];
for(int i=0;i<s.size();i++)s[i]-=h;
ve gap(s.size()-1);
for(int i=0;i<s.size()-1;i++)gap[i]=s[i+1]-s[i]-1;
if(c>=m){cout<<s.size()*m;return 0;}
int clouds=1;
//ve covered(s[s.size()-1]+1,1);
int covered=s[s.size()-1]+1;
for(int y=0;y<gap.size();y++){if(gap[y]>=ceil(m/c)){clouds++;covered-=gap[y];}}
cout<<covered*c+(m-c)*clouds;
}