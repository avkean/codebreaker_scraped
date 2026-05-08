#include <cstdio>
#include <stdio.h>
#include <stdbool.h>
#include <iostream>
#include <map>
#include <vector>
#include <climits>
#include <stack>
#include <string>
#include <queue>
#include <algorithm>
#include <set>
#include <unordered_set>
#include <unordered_map>
#include <cmath>
#include <cctype>
#include <bitset>
#include <iomanip>
#include <cstring>
#include <numeric>
#include <cassert>
using namespace std;

#define int long long
#define pii pair<int, int>
#define mp make_pair
#define pb push_back
#define fi first
#define se second

int blk = 3200, vect[10000005], l[10000005], r[10000005];
bool del[10000005];
vector<int> q[3205];
priority_queue<pii, vector<pii>, greater<pii> > pq;

int32_t main(){
	int n, k, p=0, m=0, die=0, ans=0, c=0;
	string s;
	cin>>n>>k>>s;
	for (int i=0; i<n; ++i){
		if (s[i]!=s[p]){
			++m;
			int temp=i-p;
			if (temp<blk)q[temp].pb(m);
			else pq.push(mp(temp, m));
			vect[m]=(s[p]-'0'?temp:-temp);
			die+=(s[p]-'0'?0:1);
			p=i;
		}
		c+=s[i]-'0';
	}
	++m;
	int temp=n-p;
	if (temp<blk)q[temp].pb(m);
	else pq.push(mp(temp, m));
	vect[m]=(s[p]-'0'?temp:-temp);
	die+=(s[p]-'0'?0:1);
	ans=max(ans, min(k-die, c));
	for (int i=1; i<=m; ++i)l[i]=i-1, r[i]=i+1;
	for (int ooga=0; ooga<blk;){
		if (q[ooga].empty()){
			++ooga;
			continue;
		}
		int i=q[ooga].back();
		q[ooga].pop_back();
		if (del[i])continue;
		int ll=l[i], rr=r[i];
		if (ll==0&&rr==m+1)break;
		else if ((ll==0||rr==m+1)&&vect[i]>0)continue;
		c-=abs(vect[i]);
		if (ll){
			del[ll]=1;
			vect[i]+=vect[ll];
			l[i]=l[ll];
			r[l[ll]]=i;
		}
		if (rr!=m+1){
			del[rr]=1;
			vect[i]+=vect[rr];
			r[i]=r[rr];
			l[r[rr]]=i;
		}
		--die;
		ans=max(ans, min(k-die, c));
		if (abs(vect[i])<blk)q[abs(vect[i])].pb(i);
		else pq.push(mp(abs(vect[i]), i));
	}
	while (pq.size()){
		int i=pq.top().se;
		pq.pop();
		if (del[i])continue;
		int ll=l[i], rr=r[i];
		if (ll==0&&rr==m+1)break;
		else if ((ll==0||rr==m+1)&&vect[i]>0)continue;
		c-=abs(vect[i]);
		if (ll){
			del[ll]=1;
			vect[i]+=vect[ll];
			l[i]=l[ll];
			r[l[ll]]=i;
		}
		if (rr!=m+1){
			del[rr]=1;
			vect[i]+=vect[rr];
			r[i]=r[rr];
			l[r[rr]]=i;
		}
		--die;
		ans=max(ans, min(k-die, c));
		if (abs(vect[i])<blk)q[abs(vect[i])].pb(i);
		else pq.push(mp(abs(vect[i]), i));
	}
	cout<<ans;
}