// i am a parallelogram
#include <bits/stdc++.h>
using namespace std;
#define int long long
#pragma GCC optimize("O3")
int lsB(int x) {return x & (-x);}
int query(vector<int> &ft, int x, int y) {
    if(x == 0) {
        int sum = 0;
        for(; y >= 0; y -= lsB(y + 1)) {sum += ft[y];}
        return sum;
    } else return query(ft,0,y)-query(ft,0,x-1);
}
void ptUpdate(vector<int> &ft, int x, int v) {
    for(; x < ft.size(); x += lsB(x+1)) ft[x] += v;
}
void RU(vector<int> ft[2], int a, int b, int v) {
	int N = ft[0].size();
    ptUpdate(ft[0], a, v);
    ptUpdate(ft[1], a, -a*v);
    if(b != N - 1) {
        ptUpdate(ft[0], b + 1, -v);
        ptUpdate(ft[1], b + 1, (b+1) * v);
    }
}
int RQ(vector<int> ft[2], int a, int b) {
    if(a == 0) return query(ft[0], 0, b) * (b + 1) + query(ft[1], 0, b);
    else return RQ(ft, 0, b) - RQ(ft, 0, a - 1);
}
vector<int> tr1[2], tr2[2];
vector<pair<int,int>> up1[200069], up2[200069];
struct idk{int l, r, id;};
vector<idk> qrys[200069];
inline void tri(int n, int x, int y, int v) {
	if(y==-1) return;
	if(x<n-1) RU(tr1,x+1,n-1,-v);
	RU(tr2,x-y+200069,n+200068,v);
	if(y<200068 && x<n-1) up1[y+1].push_back({x+1,v});
	if(y<200068) up2[y+1].push_back({x-y,-v});
}
int s[200069], l[200069], r[200069];
main() {
	ios_base::sync_with_stdio(0); cin.tie(0);
	int n, q; cin >> n >> q;
	for(int i=0;i<2;i++)tr1[i].resize(n,0), tr2[i].resize(n+200069,0);
	for(int i=0;i<n;i++) cin>>s[i];
	stack<int> mono;
	for(int i=0;i<n;i++) {
		while(mono.size() && s[mono.top()]<s[i]) mono.pop();
		l[i]=(mono.size()?mono.top():-n-1);
		mono.push(i);
	}
	while(mono.size()) mono.pop();
	for(int i=n-1;i>=0;i--) {
		while(mono.size() && s[mono.top()]<=s[i]) mono.pop();
		r[i]=(mono.size()?mono.top():n);
		mono.push(i);
	}
	for(int i=0;i<n;i++) {
		tri(n,r[i]-1,r[i]-l[i]-2,s[i]);
		tri(n,r[i]-1,r[i]-i-2,-s[i]);
		tri(n,i-1,i-l[i]-2,-s[i]);
	}
	int ans[q];
	for(int i=0;i<q;i++) ans[i]=-1;
	for(int ll,rr,t,i=0;i<q;i++) {
		cin >> t >> ll >> rr;
		qrys[t].push_back({ll-1,rr-1,i});
	}
	for(int i=0;i<200069;i++) {
		for(auto j: up1[i]) RU(tr1,j.first,n-1,j.second);
		for(auto j: up2[i]) RU(tr2,j.first+200069,n+200068,j.second);
		for(auto j: qrys[i]) ans[j.id]=RQ(tr1,j.l,j.r)+RQ(tr2,j.l-i+200069,j.r-i+200069);
	}
	for(int i=0;i<q;i++) cout<<ans[i]<<"\n";
}