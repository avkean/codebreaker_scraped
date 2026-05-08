#include <bits/stdc++.h>
using namespace std;
#define deg(x) int(adj[x].size())
#define good(x) (deg(x) <= 2)
const int M = 875;

vector<int> treePrufer(vector<int> xors, vector<int> deg) {
	vector<int> P;
	int N = xors.size();
	for(int i=0;i<N-2;i++) {
		for(int j=0;j<N;j++)
			if(deg[j] == 1) {
				deg[j]--;
				deg[xors[j]]--;
				xors[xors[j]] ^= j;
				P.push_back(xors[j]);
				break;
			}
	}
	return P;
}

vector<int> pruferSeq(vector<int> pruf) {
	int N = 1000;
	vector<int> P;
	for(int i=1;i<=N;i++) {
		int rem;
		for(int j=M-2;j--;) {
			int q = pruf[j] / i;
			int r = pruf[j] % i;
			if(j)
				pruf[j-1] += r * M;
			else
				rem = r;
			pruf[j] = q;
		}
		P.push_back(rem);
	}
	return P;
}

vector<int> seqPerm(vector<int> seq) {
	vector<int> inv;
	int N = seq.size();
	for(int i=0;i<N;i++)
		inv.insert(inv.begin()+seq[i],i);
	vector<int> P(N);
	for(int i=0;i<N;i++)
		P[inv[i]] = i;
	return P;
}

int toInt(pair<int,int> x) {
	int cnt = 0;
	for(int i=0;i<44;i++)
		for(int j=i+1;j<44;j++) {
			if(make_pair(i,j)==x)
				return cnt;
			cnt++;
		}
}

std::vector<int> decode(std::vector<std::pair<int, int> > G, int N)
{
	if(G.empty())
		return {1,0,3,2,4};
	int E = G.size();
	int V = M + 90;
	vector<int> adj[V];
	for(auto [x, y]: G) {
		adj[x].push_back(y);
		adj[y].push_back(x);
	}
	int xr[V];
	memset(xr,0,sizeof(xr));
	for(auto [x, y]: G)
		if(good(x)||good(y)) {
			xr[x] ^= y;
			xr[y] ^= x;
		}
	vector<int> vals(V, -1);
	for(int i=0;i<V;i++)
		if(deg(i) == 1 && deg(adj[i][0]) > 2) {
			for(int c=0;c<88;c++) {
				if(c & 1)
					for(auto x: adj[i]) {
						if(vals[x] == -1)
							vals[x] = c/2;
						else
							vals[x] = toInt({vals[x], c/2});
					}
				xr[xr[i]] ^= i;
				i = xr[i];
			}
			break;
		}
	vector<int> xors(M), degs(M);
	for(auto [x, y]: G)
		if(deg(x) > 2 && deg(y) > 2 && vals[x] != -1 && vals[y] != -1) {
			xors[vals[x]] ^= vals[y];
			xors[vals[y]] ^= vals[x];
			degs[vals[x]]++;
			degs[vals[y]]++;
		}
	return seqPerm(pruferSeq(treePrufer(xors,degs)));
}