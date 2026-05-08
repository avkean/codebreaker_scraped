#include "soccer.h"
#include <bits/stdc++.h>
using namespace std;

#define pii pair<int, int>
#define mp make_pair
#define pb push_back

int biggest_stadium(int n, vector<vector<int> > graph){
	int ans=0;
	vector<vector<int> > dp(n, vector<int>(n, 0));
	vector<int> height(n, 0);
	for (int i=0; i<n; ++i){
		vector<vector<int> > htoi(n);
		vector<int> left(n, 0), right(n, n-1);
		for (int j=0; j<n; ++j){
			if (graph[i][j])height[j]=0;
			else {++height[j]; htoi[height[j]-1].pb(j);}
		}
		stack <pii> st;
		st.push(mp(-1, -1));
		for (int j=0; j<n; ++j){
			while (st.top().first>height[j]){
				right[st.top().second]=j-1;
				st.pop();
			}
			if(st.top().first==height[j])left[j]=left[st.top().second];
            else left[j] = st.top().second+1;
            st.push(mp(height[j], j));
		}
		for (int h=0; h<=i; ++h){
			for (auto j:htoi[h]){
				int width=right[j]-left[j]+1;
				dp[i][j]=width+(i-1>=0 ? dp[i-1][j]:0);
				if (left[j]-1>=0)dp[i][j]=max(dp[i][j], width*(height[j]-height[left[j]-1])+dp[i][left[j]-1]);
				if (right[j]+1<n)dp[i][j]=max(dp[i][j], width*(height[j]-height[right[j]+1])+dp[i][right[j]+1]);
				ans=max(ans, dp[i][j]);
			}
		}
	}
	return ans;
}