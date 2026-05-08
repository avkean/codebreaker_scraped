#include<bits/stdc++.h>
using namespace std;int v(char g){return strchr("aeiou",g)!=NULL;}
int c(string s){if(s.size()<2)return 0;int x=0;for(int i=0;i<s.size()-1;i++){if(!v(s[i])||!v(s[i+1]))continue;x+=(s[i]==s[i+1])?1:-1;}return abs(x);}
int main(){ios::sync_with_stdio(0);cin.tie(0);int a,b=0;string s;cin>>a;while(a--){cin>>s;b=max(b,c(s));}cout<<b;}