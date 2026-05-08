#include <bits/stdc++.h>
using namespace std;
const int M = 875;

vector<int> permSeq(vector<int> P) {
	int N = P.size();
	vector<int> Q(N,0);
	for(int i=0;i<N;i++)
		for(int j=0;j<i;j++)
			if(P[j]<P[i])
				Q[i]++;
	return Q;
}

vector<int> seqPrufer(vector<int> P) {
	int N = P.size();
	vector<int> pruf;
	for(int i=0;i<M-2;i++) {
		for(int j=N;--j;) {
			int q = P[j] / M;
			int r = P[j] % M;
			P[j-1] += r * j;
			P[j] = q;
		}
		pruf.push_back(exchange(P[0], 0));
	}
	return pruf;
}

vector<int> pruferTree(vector<int> P) {
	vector<int> par(M);
	vector<int> deg(M,1);
	for(auto i: P)
		deg[i]++;
	P.push_back(M-1);
	for(auto i: P) {
		int pos = min_element(deg.begin(),deg.end())-deg.begin();
		deg[pos]=1e9;
		deg[i]--;
		par[pos] = i;
	}
	par[M-1] = -1;
	return par;
}

pair<int,int> toPair(int X) {
	for(int i=0;i<44;i++)
		for(int j=i+1;j<44;j++)
			if(!(X--))
				return {i,j};
}

std::vector<std::pair<int, int> > encode(std::vector<int> P)
{
	int N = P.size();
	if(N == 5)
		return std::vector<std::pair<int,int>>();
	auto par = pruferTree(seqPrufer(permSeq(P)));
	std::vector<std::pair<int,int> > G;
	for(int i=0;i<M-1;i++)
		G.push_back({par[i],i});
	for(int i=0;i<M;i++) {
		auto [x, y] = toPair(i);
		G.push_back({i,x*2+M+1});
		G.push_back({i,y*2+M+1});
	}
	for(int i=M;i<M+89;i++)
		G.push_back({i,i+1});
	return G;
}

// 875 + 122 = 997
// 874 + 875 + 875 + 121 = 2745
// 875 * 4 + 8 * 31 = 3700 + 