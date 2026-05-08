#include <bits/stdc++.h>
using namespace std;
	
#define int long long 
#define ld long double
#define show(x,y) cout << y << " " << #x << endl;
#define show2(x,y,i,j) cout << y << " " << #x << "  " << j << " " << #i << endl;
#define show3(x,y,i,j,p,q) cout << y << " " << #x << "  " << j << " " << #i << "  " << q << " " << #p << endl;
#define show4(x,y) for(auto it:y) cout << it << " "; cout << #x << endl;
typedef pair<int,int>pii;
typedef array<int,3>pi2;

int n,k;
int arr[100005];

int fw[100005];

void upd(int x, int y){	
	while(x<100005){
		fw[x]+=y;
		x+=x&(-x);
	}	
}

int sum(int x){
	int counter=0;
	while(x>0){
		counter+=fw[x];
		x-=x&(-x);
	}
	return counter;
}

int l=0;
int r=0;
int counter=0;

int cost(int lft, int rgt){
	while(lft<l){
		l--;
		counter+=sum(arr[l]-1);
		upd(arr[l],1);
	}
	while(rgt>r){
		r++;
		counter+=sum(100000)-sum(arr[r]);
		upd(arr[r],1);
	}
	while(lft>l){
		counter-=sum(arr[l]-1);
		upd(arr[l],-1);
		l++;
	}
	while(rgt<r){
		counter-=(sum(100000)-sum(arr[r]));
		upd(arr[r],-1);
		r--;
	}
	//show3(lft,lft,rgt,rgt,counter,counter);
	//for(int y=1;y<=6;y++){
		//cout << sum(y)-sum(y-1) << " ";
	//} 
	//cout << "\n";
	return counter;
}

int dp[2][100005];

void dnc(int s, int e, int optl, int optr){
	if(s>e) return;
	
	int m=(s+e)/2;
	pii best={1e15,0};
	for(int x=optl;x<=min(m,optr);x++){
		best=min(best,{(x==0?0:dp[0][x-1])+cost(x,m),x});
	}
	
	dp[1][m]=best.first;
	
	dnc(s,m-1,optl,best.second);
	dnc(m+1,e,best.second,optr);
}

void solve(){	
	cin >> n >> k;
	for(int x=0;x<n;x++){
		cin >> arr[x];
		dp[0][x]=dp[1][x]=1e15;
	}
	
	upd(arr[0],1);
	
	for(int x=0;x<k;x++){
		dnc(0,n-1,0,n-1);
		for(int y=0;y<n;y++){
			dp[0][y]=dp[1][y];
			dp[1][y]=1e15;
		}
	}
	
	cout << dp[0][n-1];
}
 
int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int t=1;
	//cin >> t;
	//freopen("in.txt","r",stdin);
	while(t--){
		solve();
	}
}
