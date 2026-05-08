#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

#define pii pair<int, int>
#define mp make_pair
#define pb push_back
#define fi first
#define se second

vector<int> construct_permutation(long long k){
	vector<long long> ord;
	for (;k;k>>=2)ord.pb(k&3ll);
	vector<int> ans;
	if (ord.back()==2)ans={0};
	else if (ord.back()==3)ans={1, 0};
	for (int i=ord.size()-2; i>=0; --i){
		int a=ans.size();
		if (!ord[i])ans.pb(a), ans.pb(a+1);
		else if (ord[i]==1ll)ans.pb(a), ans.pb(a+1), ans.insert(ans.begin(), a+2);
		else if (ord[i]==2ll)ans.pb(a), ans.pb(a+2), ans.insert(ans.begin(), a+1);
		else{
			if (ans.size()>=2&&ans[0]>ans[1])ans.pb(a), ans.pb(a+1), ans.insert(ans.begin()+2, a+2);
			else ans.pb(a), ans.pb(a+2), ans.insert(ans.begin(), a+1), ans.insert(ans.begin(), a+3);
		}
	}
	return ans;
}