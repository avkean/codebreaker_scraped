#include <bits/stdc++.h>
using namespace std;
int32_t main(){
    ios_base::sync_with_stdio(0); 
    cin.tie(0); 
    string s;
    cin >> s;
    long long thr[2000005],two=1,ans=0;
    thr[1]=1;
    for(int i=2; i<2000005; i++) thr[i]=thr[i-1]*3%1000000007;
    for(int i=0; i<s.length(); i++){
		if(s[i]=='0') continue;
		ans+=two*thr[s.length()-i]%1000000007;
		ans%=1000000007;
		two*=2;
		two%=1000000007;
	}
	cout << ans;
}
