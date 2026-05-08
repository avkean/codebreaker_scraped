#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
    string init;
    for (ll i = 0; i < 3; ++i){
      for (ll j = 0; j < 3; ++j){
        char c;
        cin >> c;
        init += c;
      }
    }
    if (init == "123456789"){
      cout << 0 << "\n";
      return 0;
    }
    vector < pair <ll, ll> > moves;
    for (ll i = 0; i < 9; ++i){
      if (i%3 == 2) continue;
      moves.push_back({i, i+1});
    }
    for (ll j = 0; j < 3; ++j){
      moves.push_back({j, j+3});
      moves.push_back({j+3, j+6});
    }
    unordered_map <string, ll> minMoves;
    queue <string> q;
    q.push(init);
    minMoves[init] = 0;
    while (!q.empty()){
      string cur = q.front();
      q.pop();
      for (auto [a, b] : moves){
        string newS = cur;
        swap(newS[a], newS[b]);
        if (minMoves[newS] == 0 || minMoves[cur]+1 < minMoves[newS]){
          minMoves[newS] = minMoves[cur]+1;
          q.push(newS);
        }
      }
    }
    cout << minMoves["123456789"] << "\n";
}