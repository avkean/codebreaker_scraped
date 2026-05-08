#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define MAXN (200005)
ll fw[MAXN];
void update(ll x,ll nval) {
    for(;x<MAXN;x+=x&(-x)) fw[x]+=nval;
}
ll query(int x) {
    ll res = 0;
    for(;x;x-=x&(-x)) res += fw[x];
    return res;
}
ll range_query(ll a,ll b) {
    return query(b) - query(a-1);
}
int main() {
	ios_base::sync_with_stdio(false);cin.tie(0);
	string s;
	cin>>s;
	ll N = s.size();
	vector<ll> v[26];
	for(ll i = 0;i < N;i++){
		v[s[i] - 'a'].push_back(i);
	}
	ll numofodd = 0;
	ll oddchar = -1;
	for(ll i = 0;i < 26;i++){
		if(v[i].size() % 2 == 1){
			numofodd++;
			oddchar = i;
		}
	}
	if(numofodd > 1 || (numofodd > 0 && N % 2 == 0)){
		cout<<-1<<'\n';
		return 0;
	}
	vector<pair<ll,ll> > pairs;
	for(ll i = 0;i < 26;i++){
		for(ll j = 0;j < v[i].size() / 2;j++){
			pairs.push_back({v[i][j],v[i][v[i].size() - 1 - j]});
		}
	}
	sort(pairs.begin(),pairs.end());
	ll ind[N];
	if(numofodd == 1){
		ind[v[oddchar][v[oddchar].size() / 2]] = (N / 2) + 1; //ind[i] is 1-indexed
	}
	for(ll i = 0;i < pairs.size();i++){
		ind[pairs[i].first] = i + 1; //ind[i] is 1-indexed
		ind[pairs[i].second] = N - i; //ind[i] is 1-indexed
	}
	ll sum = 0; //count number of inversions in the "ind[N]" array
	for(ll i = N - 1;i >= 0;i--){
		sum += range_query(1,ind[i]);
		update(ind[i],1);
	}
	cout<<sum<<'\n';
}
