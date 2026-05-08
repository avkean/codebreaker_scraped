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

int counter=0, trie[300005][26], total[300005], f[300005], ans=0, psum[300005];

void insert(int node, string s, int i){
	for (auto c:s){
		if (!trie[node][c-'a'])trie[node][c-'a']=++counter;
		node=trie[node][c-'a'];
	}
	f[i]=node;
	++psum[node];
}

int dfs(int node){
	int res=0;
	for (int i=0; i<26; ++i)if (trie[node][i])res+=dfs(trie[node][i]), psum[node]+=psum[trie[node][i]];
	if (node)res+=(psum[node]*(psum[node]-1))/2;
	return res;
}

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, a;
	string s;
	cin>>n;
	for (int i=1; i<=n; ++i)cin>>a>>s, insert(f[a], s, i);
	cout<<dfs(0);
}