#include<bits/stdc++.h>
using namespace std;
int main(){

int n, ans=0;
	string s;
    char now=' ';
	cin>>n>>s;
	for (int i = 0; i<n;i++){
		if (s[i] != now) ans +=1; now = s[i];
	}
    cout<<ans;
	return 0;
}