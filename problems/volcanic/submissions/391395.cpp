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
typedef pair<long double, ll> pd;
typedef pair<ll, string> ps;
typedef pair<ll, ll> pi;
ll r,c,n;
ll s1, s2, e1, e2;
ll start, ending, limit;
vector<ll> valcano;
vector<ll> mindist;

vector<ll> reachable;
void bfs()
{
	queue<ll> q;
	vector<bool> visited(r*c, false);
	mindist.assign(r*c, LLONG_MAX);
	for (ll u: valcano)
	{
		mindist[u] = 0;
		q.push(u);
	}
	while (q.size())
	{
		ll now = q.front();
		q.pop();
		if (visited[now]) continue;
		visited[now] = true;
		if (now+1<r*c && (now+1)%c!=0) 
		{
			if (mindist[now]+1<mindist[now+1])
			{
				mindist[now+1] = mindist[now]+1;
				q.push(now+1);
			}
		}
		if (now+1-c>=0 && (now+1-c)%c!=0) // top right
		{
			if (mindist[now]+1<mindist[now+1-c])
			{
				mindist[now+1-c] = mindist[now]+1;
				q.push(now+1-c);
			}
		}
		if (now+1+c<r*c && (now+1+c)%c!=0) // bottom right
		{
			if (mindist[now]+1<mindist[now+1+c])
			{
				mindist[now+1+c] = mindist[now]+1;
				q.push(now+1+c);
			}
		}

		if (now-1>=0 && (now-1)%c!=c-1) 
		{
			if (mindist[now]+1<mindist[now-1])
			{
				mindist[now-1] = mindist[now]+1;
				q.push(now-1);
			}
		}
		if (now-1+c<r*c && (now-1+c)%c!=c-1) // bottom left
		{
			if (mindist[now]+1<mindist[now-1+c])
			{
				mindist[now-1+c] = mindist[now]+1;
				q.push(now-1+c);
			}
		}
		if (now-1-c>=0 && (now-1-c)%c!=c-1) // bottom left
		{
			if (mindist[now]+1<mindist[now-1-c])
			{
				mindist[now-1-c] = mindist[now]+1;
				q.push(now-1-c);
			}
		}

		if (now/c<r-1) 
		{
			if (mindist[now]+1<mindist[now+c])
			{
				mindist[now+c] = mindist[now]+1;
				q.push(now+c);
			}
		}
		if (now/c>0) 
		{
			if (mindist[now]+1<mindist[now-c])
			{
				mindist[now-c] = mindist[now]+1;
				q.push(now-c);
			}
		}
	}
}

void dfs(ll now)
{
	//show(now);
	if (reachable[now]) return;
	reachable[now] = true;
	if ((now+1)<r*c && (now+1)%c!=0 && mindist[now+1]>limit) dfs(now+1);
	if (now-1>=0 && (now-1)%c!=c-1&& mindist[now-1]>limit) dfs(now-1);
	if (now/c<r-1&& mindist[now+c]>limit) dfs(now+c);
	if (now/c>0&& mindist[now-c]>limit) dfs(now-c);
}
bool can(ll radius)
{
	limit = radius;
	reachable.assign(r*c, false);
	if (mindist[start]> limit) dfs(start);
	//show2(start, ending);
	return reachable[ending];
}
int main()
{
	cin >> r >> c;
	cin >> s1 >> s2 >> e1 >> e2;
	start = s2*c+s1;
	ending = e2*c+e1;
	cin >> n;

	valcano.resize(n);
	for (ll i=0; i<n; ++i)
	{
		cin >> s1 >> s2;
		valcano[i] = s2*c + s1;
	}
	bfs();
	//for (ll i=0; i<r*c;++i) cout << mindist[i] << endl;
	if (!can(0)) {cout << -1 << endl; return 0;}
	ll lo = 0, hi = max(r,c);
	while (lo!=hi)
	{
		ll mid = (lo+hi+1)/2;
		if (can(mid))lo = mid;
		else hi = mid-1;
	}
	cout << lo << endl;
	return 0;
}