#include <bits/stdc++.h>
using namespace std;
#define int long long

int n;
int k[40][2];
vector <int> sub[2];

void idk(int i, int sum, int r, int t){
	if(i==r){
		sub[t].push_back(sum);
		return;
	}
	idk(i+1,sum+k[i][0],r,t);
	idk(i+1,sum+k[i][1],r,t);
}

signed main (void){
	int m;
	cin >> n >> m;
	for (int i=0;i<n;i++){
		cin>>k[i][0]>>k[i][1];
	}
	idk(0,0,n/2,0);
	idk(n/2,0,n,1);
	sort(sub[0].begin(),sub[0].end());
	sort(sub[1].begin(),sub[1].end());
	int pointer=sub[1].size()-1, opt=-1;
	for (int i=0; i<sub[0].size(); i++){
		while (sub[1][pointer]+sub[0][i]>=m){
			pointer--;
			if (pointer<0) break;
		}
		if (pointer<0) break;
		
		opt=max(opt, sub[1][pointer]+sub[0][i]);
	}
	
	cout << opt;
}