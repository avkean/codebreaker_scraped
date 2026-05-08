#include <bits/stdc++.h>
using namespace std;
const int MOD = 998244353;
int bt[18];
vector<int> add(vector<int> A, vector<int> B) {
	for(int i=0;i<B.size();i++) if((A[i]+=B[i])>=MOD) A[i]-=MOD;
	return A;
}
vector<int> sub(vector<int> A, vector<int> B) {
	for(int i=0;i<B.size();i++) if((A[i]-=B[i])<0) A[i]+=MOD;
	return A;
}
vector<int> solve(vector<int> A, vector<int> B) {
	int sz = 31^__builtin_clz(A.size());
	if(!sz) return {(1LL*A[0]*B[0])%MOD};
	vector<int> A0, A1, B0, B1;
	for(int i=0;i<(1<<(sz-1));i++) A0.push_back(A[i]),B0.push_back(B[i]);
	for(int i=(1<<(sz-1));i<(1<<sz);i++) A1.push_back(A[i]),B1.push_back(B[i]);
	if(__builtin_popcount(bt[sz-1])==2) {
		if(bt[sz-1]==9) swap(A0,A1);
		if(bt[sz-1]==5) {
			A1=add(A0,A1);
			fill(A0.begin(),A0.end(),0);
		}
		if(bt[sz-1]==10) {
			A0=add(A0,A1);
			fill(A1.begin(),A1.end(),0);
		}
		if(bt[sz-1]==3) {
			B1=add(B0,B1);
			fill(B0.begin(),B0.end(),0);
		}
		if(bt[sz-1]==12) {
			B0=add(B0,B1);
			fill(B1.begin(),B1.end(),0);
		}
		vector<int> C = solve(add(A0,A1),add(B0,B1)), D = solve(sub(A0,A1),sub(B0,B1));
		vector<int> ans(1<<sz);
		for(int i=0;i<(1<<(sz-1));i++) ans[i]=(C[i]+D[i])*499122177LL%MOD,ans[i|(1<<(sz-1))]=(C[i]-D[i]+MOD)*499122177LL%MOD;
		return ans;
	}
	if(!bt[sz-1]) {
		vector<int> x = solve(add(A0,A1),add(B0,B1));
		x.resize(1<<sz,0);
		return x;
	}
	if(bt[sz-1]==15) {
		vector<int> x = solve(add(A0,A1),add(B0,B1)), ans(1<<(sz-1),0);
		for(auto i: x) ans.push_back(i);
		return ans;
	}
	bool fl;
	if(__builtin_popcount(bt[sz-1])==1) fl=1;
	else fl=0;
	if(((bt[sz-1]^(fl?15:0))&12)^12) swap(A0,A1);
	if(((bt[sz-1]^(fl?15:0))&10)^10) swap(B0,B1);
	vector<int> C = solve(add(A0,A1),add(B0,B1)), D = solve(A0,B0);
	C = sub(C,D);
	if(fl) {
		for(auto i: D) C.push_back(i);
		return C;
	}
	for(auto i: C) D.push_back(i);
	return D;
}
main() {
	int n; cin >> n;
	vector<int> A(1<<n), B(1<<n);
	for(int i=0;i<(1<<n);i++) cin>>A[i];
	for(int i=0;i<(1<<n);i++) cin>>B[i];
	for(int i=0;i<n;i++) {
		string s; cin >> s;
		bt[i] = (s[0]&1)|((s[1]&1)<<1)|((s[2]&1)<<2)|((s[3]&1)<<3);
	}
	vector<int> v = solve(A,B);
	for(auto i: v) cout<<i<<" ";
}