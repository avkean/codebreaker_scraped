#include "weightedguess.h"
#include <bits/stdc++.h>
#define pii pair<int,int>
#define ff first
#define ss second
#define pb push_back
#define gcd __gcd
#define mp make_pair
using namespace std;
int n1,m,k,i,j,ans,d[2001][2001],mod=1e7;
int a[2001][2001];
void init(int n, vector<int> c){
	n1=n;
	for(k=0; k<=n; k++)a[k][k]=0, d[i][i]=i;
	for(int i=0; i<=n; i++)for(int j=0; j<=n; j++)d[i][j]=0;
	for(k=1; k<n; k++){
		for(int l=0; l+k<=n; l++){
			int r=l+k;
			a[l][r]=mod;
			for(int i=l; i<=r; i++){
				int saba=max(a[l][i-1],a[i+1][r])+c[i];
				if(saba<a[l][r]){
					d[l][r]=i;
					a[l][r]=saba;
				}
			}
			//cout<<l<<" "<<r<<" "<<a[mp(l,r)]<<" "<<d[l][r]<<endl;
		}
	}
}
int guess() {
	int l,r;
	l=0; r=n1-1;
	while(l<=r){
		if(l==r)return r;
 		int gio=query(d[l][r]);
		if(gio==1)l=d[l][r]+1;
		if(gio==-1)r=d[l][r]-1; if(gio==0)return d[l][r];
 
	}
	return 0;
}
