#include <bits/stdc++.h>
using namespace std;
#define int long long 

int32_t main(){
int a,b;
cin>>a>>b;
int arr[a+1][b+1] = {};
vector<pair<int,int>> v;
for (int i=0; i<a; i++){
int c,d;
cin>>c>>d;
v.push_back({c,d});
}
arr[0][b]=1;
int mv=1;
for (int i=1; i<a+1; i++){
	auto[r,l]=v[i-1];
	for (int j=0; j<b+1; j++){
		if (arr[i-1][j]>0){
			//cout<<i-1<<" "<<j<<endl;
			arr[i][j]=arr[i-1][j];

		}
		if (j+r>b) continue;
		if (arr[i-1][j+r]>0){
			arr[i][j]=max(arr[i-1][j+r]+l,arr[i][j]);
			mv=max(mv,arr[i][j]);
			//cout<<j<<r<<endl;
			//cout<<mv<<endl;
		}
	}
}
cout<<mv-1<<endl;


}