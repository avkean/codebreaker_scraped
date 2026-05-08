#include <bits/stdc++.h>

using namespace std;


int main(){
	std::ios::sync_with_stdio(false); cin.tie(0);
	long long N;
	cin>>N;
	long long arr[N];
	for (long long a1=0; a1<N; a1++){
		cin>>arr[a1];
	}

	long long count=0;
	for (long long a2=0; a2<N; a2++){
		count=count+arr[a2]*(arr[a2]+1)/2;
		count=count%1000000007;
	}
	cout<<count%1000000007;
	
	
	
	
	
}
