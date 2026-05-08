#include <bits/stdc++.h>

using namespace std;


int main(){
	int n;
	int k;
	cin>>n>>k;
	for (int a1=0; a1<k-1; a1++){
		if (n%2==0){
			n=n/2;
		}
		else {
			n=3*n+1;
		}
		if (n==1){
			cout<<"-1";
			return 0;
		}
	}
	cout<<n;
	
	
	
	
	
	
	
	
	
	
	
	
	
	
}