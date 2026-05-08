#include <bits/stdc++.h>
using namespace std;
#define int long long 

int32_t main(){

int a,b;
cin>>a>>b;
int arr[a][b];
int totalone=0;
for (int i=0; i<a; i++){
	for (int j=0; j<b; j++){
		int x;
		cin>>x;
		if (x==0){
			arr[i][j]=-1;
		} else if (x==1){
			arr[i][j]=1;
			totalone++;
		}
	}
}
int high=0;
for (int i=0; i<a; i++){
	vector<int> v(b,0);
	for (int j=i; j<a; j++){
		
		int current=0;
		for (int k=0; k<b; k++){
			v[k]+=arr[j][k];
			current+=v[k];
			if (current>high){
				high=current;
			}
			if (current<0){
				current=0;
			}
		}
	}
}
cout<<totalone-high<<endl;

}