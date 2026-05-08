#include <bits/stdc++.h>

using namespace std;

set<int> adjList[10010];
int matchedTo[10010];
bool matchedPrev[10010];
bool visited[10010];
int n;

bool dfs(int u) { // return 1 if augmenting path found, 0 otherwise
    if (visited[u]) return 0; // only visit each vertex once
    visited[u] = 1;
    for (auto i : adjList[u]) { // for each neighbour
        // if unmatched or found an augmenting path
        if (matchedTo[i] == -1 || dfs(matchedTo[i])) {
            matchedTo[i] = u; // update matches
            //matchedTo[u] = i;
            return 1; // found augmenting path
        }
    }
    // no augmenting path
    return 0;
}

int main(){
    cin.sync_with_stdio(false);
    cin.tie(0);
    int m; cin >> n >> m;
    set<int> s;
    for(int i = 1; i < n; i++)
        s.insert(i);
    for(int i = 0; i < m; i++){
        int a, b; cin >> a >> b;
        s.erase(b);
        adjList[a].insert(b);
    }
    if(s.size()){
        cout << -1;
        return 0;
    }
    memset(matchedTo, -1, sizeof matchedTo);
    memset(matchedPrev, false, sizeof matchedPrev);
    int MCBM = 0, ans = 0;
    while(MCBM < n-1){
        for (int i = 0; i < n ; i++) {
			if(matchedPrev[i]==1)continue;
            memset(visited, 0, sizeof visited);
            if(dfs(i)==1)MCBM++;
            else matchedPrev[i]=1;
        }
        ans++;
        /*cout << "ITERATION " << ans << ": \n
        for(int i = 0; i < n; i++) cout << i << " is matched to " << matchedTo[i] << " " << matchedPrev[matchedTo[i]] << endl;
        cout << "MCBM " << MCBM << endl;*/
    }
    cout << ans;
}