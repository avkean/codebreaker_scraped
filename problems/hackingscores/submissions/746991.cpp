#include <bits/stdc++.h>
using namespace std;
 
 
#define F first
#define S second
#define PB push_back
#define MP make_pair
#define IMAX INT_MAX
#define LLMAX LLONG_MAX
#define int long long
#define ld long double
#define p_q priority_queue
#define INF LLONG_MAX
#define MOD 1000000007
#define MAX_N 1000005
 
typedef long long ll;
 
 

	
	
int32_t main(){
	ios_base::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	
	int n,t,g,k;cin>>n>>t>>g>>k;
	
	vector<int> arr(n);
	for(int i=0;i<n-1;i++)cin>>arr[i];
	
	int pan;cin>>pan;
	
	sort(arr.begin(),arr.end(),greater<>());
	
	int end = pan+k*t;
	
	for(int i=g-1;i<n-1;i++){
		if(arr[i]>end){
			t -= (arr[i]-end+k-1)/k;
		}
	}
	
	if(t>=0){
		cout<<"Gold medal is mine!";
	}else if(t<0){
		cout<<"Time to cry forever!";
	}	
	
	
	
	
   
 
	return 0;
}
