#include "basma.h"
#include <bits/stdc++.h>
using namespace std;

#define mp make_pair
#define pii pair<int, int>
#define fi first
#define se second
#define pb push_back

vector<bool> receive_message(vector<vector<bool> > vect){
	vector<bool> ans, c(31);
	vector<int> id(31);
	for (int i=0; i<31; ++i)for (int j=0; j<31; ++j)if (vect[j][i]){
		id[i]=j+1;
		break;
	}
	for (int i=0; i<31; ++i){
		int node=i, cc=0;
		vector<bool> visited(31, 0);
		while (!visited[node])visited[node]=1, ++cc, node=(node+id[node])%31;
		if (cc==16){
			for (int i=0; i<31; ++i)c[i]=!visited[i];
			break;
		}
	}
	for (int i=0; i<66; ++i)for (int j=0; j<31; ++j)if (!c[j]&&i>=id[j])ans.pb(vect[i][j]);
	while (!ans.back())ans.pop_back();
	ans.pop_back();
	return ans;
}