#include<bits/stdc++.h>
using namespace std;int prime(int x){if(x<2)return 0;if(x<4)return 1;if(x%2<1||x%3<1)return 0;for(int i=5;i<=x/i;i+=2)if(x%i<1)return 0;return 1;}
int main(){ios::sync_with_stdio(0);cin.tie(0);int n,m;cin>>n>>m;for(int i=0;i<n;i++)cout<<"1 ";}