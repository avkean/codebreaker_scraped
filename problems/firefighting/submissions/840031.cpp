#include <iostream>
#include <vector>
#include <utility>

using namespace std;

long long N, K;

vector<long long> firestations;
vector<vector<pair<long long, long long>>> tree;
// store farthest uncovered node
vector<long long> farthest;
// store nearest firestation
vector<long long> nearest;

void dfs(long long curr_node, long long parent, long long parent_dist){
    for(int i = 0; i < tree[curr_node].size(); i++){
        if(tree[curr_node][i].first == parent){
            continue;
        }

        dfs(tree[curr_node][i].first, curr_node, tree[curr_node][i].second);
    }

    // by default, there are no firestations, and the farthest uncovered is self
    farthest[curr_node] = 0;
    nearest[curr_node] = 1000000000000000000;
    for(int i = 0; i < tree[curr_node].size(); i++){
        if(tree[curr_node][i].first == parent){
            continue;
        }

        pair<long long, long long> child = tree[curr_node][i];

        farthest[curr_node] = max(farthest[curr_node], farthest[child.first] + child.second);
        nearest[curr_node] = min(nearest[curr_node], nearest[child.first] + child.second);
    }

    if (farthest[curr_node] + nearest[curr_node] <= K) {
        farthest[curr_node] = -1000000000000000000; 
    }

    if (farthest[curr_node] + parent_dist > K) {
        firestations.push_back(curr_node);
        // nearest firestation is now self
        // there is no farthest uncovered in subtree
        nearest[curr_node] = 0;
        farthest[curr_node] = -1000000000000000000;
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    cin >> N >> K;

    tree.resize(N);
    farthest.resize(N);
    nearest.resize(N);

    for(int i = 0; i < N - 1; i++){
        long long a, b, d;
        cin >> a >> b >> d;
        a--;b--;
        tree[a].push_back(make_pair(b, d));
        tree[b].push_back(make_pair(a, d));
    }

    dfs(0, -1, K+1);

    cout << firestations.size() << "\n";
    for(int i = 0; i < firestations.size(); i++){
        cout << firestations[i] + 1 << ' ';
    }
    cout << "\n";
}