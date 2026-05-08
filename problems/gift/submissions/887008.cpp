#include <bits/stdc++.h>
using namespace std;

int main(){
	int n,k, count=0; cin>>n>>k;
	vector<int> gift(n);
	for(int i=0; i<n; i++){
		cin>>gift[i];}
	for(int i=0; i<n-1; i++){
		if(gift[i]-k >= gift[i+1]){count++;}}
	cout<<count;
	}
