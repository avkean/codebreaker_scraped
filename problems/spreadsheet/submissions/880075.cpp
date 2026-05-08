#include<bits/stdc++.h>
using namespace std;using ll=long long;int main(){ios::sync_with_stdio(0);cin.tie(0);ll a,b,c;cin>>a>>b>>c;c=abs(c);ll d=c/b,e=c%b;if(e)d++;cout<<(d>a?-1:d);}