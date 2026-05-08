#include<bits/stdc++.h>
#define int long long
using namespace std;

int n, m;
int global = 1;

vector<pair<int, int>> vec;
priority_queue<int, vector<int>, greater<int>> pq;

bool cmp(pair<int, int> &a, pair<int, int> &b){
    if(a.first == b.first){
        return a.second > b.second;
    }

    return a.first < b.first;
}

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    cin >> n >> m;

    vec = vector<pair<int, int>>(n);
    for(int i = 0; i<n; i++){
        cin >> vec.at(i).second;
    }
    for(int i = 0; i<n; i++){
        int x;
        cin >> x;
        vec.at(i).second -= x;
    }
    for(int i = 0; i<n; i++){
        cin >> vec.at(i).first;
    }

    sort(vec.begin(), vec.end(), cmp);

    int ans = 0;

    for(auto itr : vec){
        if(itr.second > 0){
            if(global <= itr.first){
                if(global <= m){
                    ans += itr.second;
                    pq.push(itr.second);

                    global++;
                }
            }else if(!pq.empty()){
                if(itr.second > pq.top()){
                    ans += itr.second;
                    ans -= pq.top();
                    pq.pop();
                    pq.push(itr.second);
                }
            }
        }
    }

    // for(auto itr : vec){
    //     cout << itr.first << " " << itr.second << "\n";
    // }

    cout << ans;

    return 0;
}