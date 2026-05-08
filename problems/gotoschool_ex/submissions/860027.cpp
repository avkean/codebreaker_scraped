#include <bits/stdc++.h>
using namespace std;
int main(){std::ios::sync_with_stdio(0);cin.tie(NULL);cout.tie(NULL);int g;cin>>g;vector<int>v(g+1);for(int i=0;i<g;i++){int y;cin>>y;v[y]=i;};for(int i=1;i<=g;i++)cout<<v[i]+1<<' ';}