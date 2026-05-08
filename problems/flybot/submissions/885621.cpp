#include<bits/stdc++.h>
using namespace std;int main(){int h,w;cin>>h>>w;int g[h][w]={0};g[0][0]=1;string s;cin>>s;for(int i=1;i<w;i++){if(s[i]=='X')g[0][i]=0;else g[0][i]=g[0][i-1];}
for(int b=1;b<h;b++){cin>>s;if(s[0]=='X')g[b][0]=0;else g[b][0]=g[b-1][0];for(int c=1;c<w;c++)if(s[c]=='X')g[b][c]=0;else g[b][c]=(g[b-1][c]+g[b][c-1])%1000000007;}
cout<<g[h-1][w-1];}