#include<bits/stdc++.h>
#define pb push_back
#define mp make_pair
#define int long long
#define vi vector<int>
#define vvi vector<vector<int>>
#define pii pair<int, int>
#define vpii vector<pair<int, int>>
#define vc vector<char>
#define vb vector<bool>
#define mii map<int,int>
#define f0r(i,n) for(int i=0;i<n;i++)
#define FOR(i,k,n) for(int i=k;i<n;i++)
#define all(v) (v).begin(),(v).end()
#define rall(v) (v).rbegin(),(v).rend()
#define in(a) int a; cin>>a
#define in2(a,b) int a,b; cin>>a>>b
#define in3(a,b,c) int a,b,c; cin>>a>>b>>c
#define in4(a,b,c,d) int a,b,c,d; cin>>a>>b>>c>>d
#define vin(v,n); vi v(n); f0r(i,n){cin>>v[i];}
#define out(a) cout<<a<<'\n'
#define out2(a,b) cout<<a<<' '<<b<<'\n'
#define out3(a,b,c) cout<<a<<' '<<b<<' '<<c<<'\n'
#define out4(a,b,c,d) cout<<a<<' '<<b<<' '<<c<<' '<<d<<'\n'
#define vout(v) for(auto u : v){cout<<u<<' ';} cout<<'\n'
#define dout(a) cout<<a<<' '<<#a<<'\n'
#define dout2(a,b) cout<<a<<' '<<#a<<' '<<b<<' '<<#b<<'\n'
#define yn(x); if(x){cout<<"YES"<<'\n';}else{cout<<"NO"<<'\n';}
const int leg = 1e9 + 7;
const int mod = 998244353;
using namespace std;
const int mxn = 2005;
vi adj[mxn];
vi adj2[mxn];
vi adj3[mxn];
int rowcnt = 0;
int colcnt = 0;
mii rowenum;
mii colenum;
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(NULL);
	//ifstream cin(".in");
	//ofstream cout(".out");
	in(n);
	vvi v(n, vi(3));
	f0r(i,n){
		in3(a,b,c);
		v[i] = {a,b,c};
	}
	set<int>colours;
	f0r(i,n){
		colours.insert(v[i][2]);
	}
	mii colourenum;
	int cnt = 0;
	for(auto u : colours){
		colourenum[u] = cnt;
		cnt++;
	}
	f0r(i,n){
		v[i][2] = colourenum[v[i][2]];
	}
	map<int, vpii>r;
	map<int, vpii>c;
	f0r(i,n){
		r[v[i][0]].pb(mp(v[i][1], i));
		c[v[i][1]].pb(mp(v[i][0], i));
	}
	for(auto u : r){
		sort(all(u.second));
		vi tmp;
		f0r(i, u.second.size()){
			if(i == 0 || u.second[i].first == u.second[i-1].first + 1){
				tmp.pb(u.second[i].second);
			}
			else{
				f0r(j, tmp.size()){
					rowenum[tmp[j]] = rowcnt;
				}
				f0r(j, tmp.size()){
					FOR(k, j+1, tmp.size()){
						adj3[tmp[j]].pb(tmp[k]);
						adj3[tmp[k]].pb(tmp[j]);
					}
				}
				tmp.clear();
				tmp.pb(u.second[i].second);
				rowcnt++;
			}
		}
		f0r(j, tmp.size()){
			rowenum[tmp[j]] = rowcnt;
		}
		f0r(j, tmp.size()){
			FOR(k, j+1, tmp.size()){
				adj3[tmp[j]].pb(tmp[k]);
				adj3[tmp[k]].pb(tmp[j]);
			}
		}
		rowcnt++;
	}
	
	for(auto u : c){
		sort(all(u.second));
		vi tmp;
		f0r(i, u.second.size()){
			if(i == 0 || u.second[i].first == u.second[i-1].first + 1){
				tmp.pb(u.second[i].second);
			}
			else{
				f0r(j, tmp.size()){
					colenum[tmp[j]] = colcnt;
				}
				f0r(j, tmp.size()){
					FOR(k, j+1, tmp.size()){
						adj[tmp[j]].pb(tmp[k]);
						adj[tmp[k]].pb(tmp[j]);
					}
				}
				tmp.clear();
				tmp.pb(u.second[i].second);
				colcnt++;
			}
		}
		f0r(j, tmp.size()){
			colenum[tmp[j]] = colcnt;
		}
		f0r(j, tmp.size()){
			FOR(k, j+1, tmp.size()){
				adj[tmp[j]].pb(tmp[k]);
				adj[tmp[k]].pb(tmp[j]);
			}
		}
		colcnt++;
	}
	f0r(i,n){
		FOR(j, i+1, n){
			if(v[i][2] == v[j][2]){
				adj2[i].pb(j);
				adj2[j].pb(i);
			}
		}
	}
	
	int ans = 0;
	f0r(i, n){
		queue<pii>q;
		q.push(mp(i,0));
		q.push(mp(i,1));
		vi dist(n, 4e18);
		dist[i] = 0;
		vb visr(rowcnt);
		vb visc(colcnt);
		vb viscol(colours.size());
		while(!q.empty()){
			int node = q.front().first;
			int mode = q.front().second;
			//dout2(node,mode);
			q.pop();
			if(mode != 0){
				if(!visc[colenum[node]]){
					visc[colenum[node]] = 1;
					for(auto u : adj[node]){
						if(dist[u] == 4e18){
							dist[u] = dist[node] + 1;
							ans = max(ans, dist[u]);
							q.push(mp(u, 0));
						}
					}
				}
				
			}
			if(mode != 1){
				if(!viscol[v[node][2]]){
					viscol[v[node][2]] = 1;
					for(auto u : adj2[node]){
						if(dist[u] == 4e18){
							dist[u] = dist[node] + 1;
							ans = max(ans, dist[u]);
							q.push(mp(u, 1));
						}
					}
				}
				
			}
			if(mode != 2){
				if(!visr[rowenum[node]]){
					visr[rowenum[node]] = 1;
					for(auto u : adj3[node]){
						if(dist[u] == 4e18){
							dist[u] = dist[node] + 1;
							ans = max(ans, dist[u]);
							q.push(mp(u, 2));
						}
					}
				}
				
			}
		}
		//vout(dist);
	}
	out(ans);
	
	
}
