#include <bits/stdc++.h>
using namespace std;
#define int long long 

int32_t main(){
int r,c,d,k;
cin>>r>>c>>d>>k;
string s;
int arr[r][c];
int dp[r][c];
vector<pair<int,int>> v;
for(int i=0; i<r; i++){
	cin>>s;
	int k=0;
	for (char a:s){
		if (a=='.'){
			arr[i][k]=0;
		}else if(a=='S'){
			arr[i][k]=1;
		}else if(a=='M'){
			v.push_back({i,k});
			arr[i][k]=2;
		}
		k++;
	}
}
int counter=0;
for (int i=0; i<r; i++){
	if (arr[i][0]==1){
		counter++;
	}
	dp[i][0]=counter;
}
for(int i=1; i<c; i++){
	counter=0;
	for (int j=0; j<r; j++){
			if (arr[j][i]==1){
				counter++;
			}
			dp[j][i]=dp[j][i-1]+counter;
	}
}
int mcount=0;
int vsize=v.size();
for (int i=0; i<vsize; i++){
	
	auto[rm,cm]=v[i];
	int rmax = rm+d;
	int cmax = cm+d;
	if (rmax >=r){
		rmax = r-1;
	}
	if (cmax >=c){
		cmax = c-1;
	}
	int rmin = rm-d-1;
	int cmin = cm-d-1;
	int scount=dp[rmax][cmax];
	
	if (rmin>=0 && cmin>=0){
		scount-=dp[rmin][cmax]+dp[rmax][cmin]-dp[rmin][cmin];
	}else if (rmin>=0){
		scount-=dp[rmin][cmax];
	}else if (cmin>=0){
		scount-=dp[rmax][cmin];
	}
	if (scount>=k){
		mcount++;
		//cout<<rm<<" "<<cm<<endl;
	}
}

cout<<mcount<<endl;

}
