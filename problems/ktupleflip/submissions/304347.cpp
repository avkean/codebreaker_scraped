#include <bits/stdc++.h>
using namespace std;
int32_t main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,k;
    cin >> n >> k;
    string s;
    cin >> s;
    long long cnt=0;
    vector<int> uwu;
    for(int i=n-1; i>=0; i--){
		if(s[i]=='0') cnt++;
		else uwu.push_back(cnt);
	}
	reverse(uwu.begin(),uwu.end());
	n=uwu.size();
	if(n<=k){
		cout << 0;
		return 0;
	}
	long long ans,cur=0,lvl=0,sz;
	for(int i=n-1; i>=k; i--){
		cur+=uwu[i];
	}
	sz=n-k;
	while(sz>0&&uwu[k+sz-1]==lvl){
		sz--;
	}
	ans=cur;
	for(int i=k-1; i>=0; i--){
		cur+=uwu[i]-lvl;
		sz++;
		cur-=sz;
		lvl++;
		while(sz>0&&uwu[i+sz-1]==lvl){
			sz--;
		}
		ans=min(ans,cur);
	}
	cout << max(ans,0LL);
}
