#include <bits/stdc++.h>
using namespace std;
#define int long long 

int x=0;
int y=0;
int arr[41][41];
int a,b;
int sum=0;
int dx[] = {0, 0, -1, 1};
int dy[] = {1, -1, 0, 0};
void eating(){
int value=-1;
int storex=x;
int storey=y;
	for (int i=0; i<4; i++){
	int nx=x+dx[i];
	int ny=y+dy[i];
	if (nx < 0 || ny < 0) continue;
	if (arr[nx][ny]>value){
		//cout<<"test"<<endl;
	value=arr[nx][ny];
	storex=nx;
	storey=ny;
	}
	
	}
	arr[storex][storey]=0;
	x=storex;
	y=storey;
	//cout<<x<<" "<<y<<endl;
	sum+=value;
	if (storex+1==a && storey+1==b){
	return;
	}
	eating();
}

int32_t main(){
cin>>a>>b;
for (int i=0; i<a; i++){
	for(int j=0; j<b; j++){
		cin>>arr[i][j];
	}
}
sum+=arr[0][0];
arr[0][0]=0;
eating();
cout<<sum<<endl;
}