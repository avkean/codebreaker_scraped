#include <bits/stdc++.h>
//#include "bits_stdc++.h"
#define f first
#define s second
#define mp make_pair
#define pb push_back
#define lb lower_bound
#define ub upper_bound
#define show(x) cerr << #x << " is " << x << endl;
#define show2(x,y) cerr << #x << " is " << x << " " << #y << " is " << y << endl;
#define show3(x,y,z) cerr << #x << " is " << x << " " << #y << " is " << y << " " << #z << " is " << z << endl;
using namespace std;
typedef long long ll;
typedef pair<ll, ll> pi;


vector<ll> link1, size1;
ll find(ll x) {return (link1[x]==x?x:link1[x] = find(link1[x]));}
void unite(ll a, ll b)
{
	a = find(a), b = find(b);
	if (a==b) return;
	if (size1[a]<size1[b]) swap(a,b);
	link1[b]= a;
}

void build_road(int X, int Y);
bool rebuild(int N, std::vector<int> D, bool K)
{
	ll summ = 0;
	link1.resize(N); size1.assign(N, 1);
	bool zero =false;
	for (ll i=0; i<N; ++i) link1[i] = i;
	vector<pi> edges;
	set<pi> s;
	for (ll i=0; i<N; ++i) 
	{
		if (D[i]==0) {zero = true; continue;}
		s.insert(mp(D[i],i));
		summ+=D[i];
	}
	//if ((summ<2*N-2 || zero) && K==true) return false;
	//if (summ%2) return false;
	while (!s.empty())
	{
		ll counter = s.begin()->f, from = s.begin()->s;
		s.erase(s.begin());
		if (s.size()<counter) return false;
		vector<pi> toadd;
		while (counter--)
		{
			auto it = --s.end();
			ll c = it->f, f = it->s;
			s.erase(it);
			if (c-1>0) toadd.pb(mp(c-1, f));
			edges.pb(mp(from, f));
			unite(f, from);
		}
		for (pi x : toadd) s.insert(x);
		
	}
	if (K) for (ll i=0; i<N; ++i) if (find(i)!=find(0)) return false;
	for (ll i=0; i<edges.size(); ++i) build_road(edges[i].f, edges[i].s);
	return true;
}