#include<bits/stdc++.h>
#define int long long
using namespace std;

signed main(){
   int a,b,c;
	cin>>a>>b>>c;
	if (a == 0 || b == 0 || c==0){
         cout<<"FAIL";
		return 0;
	}
    c += a + b;
	if (c <= 60) {
        cout<<"FAIL";
	} else if (c <= 74) cout<<"PASS";
	else if (c <= 84) cout<<"SILVER";
	else cout<<"GOLD";
	return 0;
}