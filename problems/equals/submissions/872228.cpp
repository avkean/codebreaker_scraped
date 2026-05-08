#include<bits/stdc++.h>
using namespace std;
struct dsu{
   int n , cnt;
   vector<int> P , sz;
   dsu(int _size){
      n = _size;
      cnt = _size;
      P = vector<int>(_size + 1);
      iota(P.begin() , P.end() , 0);
      sz = vector<int>(_size + 1);
      fill(sz.begin() , sz.end() , 1);
   }  
   function<int(int)> find = [&](int u){
      return u == P[u] ? u : P[u] = find(P[u]);
   };
   function<bool(int , int)> join = [&](int u , int v){
      u = find(u);
      v = find(v);
      if(u != v){
         if(sz[u] < sz[v]){
            swap(u , v);
         }
         P[v] = u;
         sz[u] += sz[v];
         --cnt;
         return true;
      }
      return false;
   };
};
int main(){
   int N , M;
   cin >> N >> M;

   vector<int> P(N + 1);
   for(int i = 1;i <= N;i ++){
      cin >> P[i];
   }

   dsu Y(N);
   for(int i = 0;i < M;i ++){
      int a , b;
      cin >> a >> b;
      Y.join(P[a] , P[b]);
   }

   int ans = 0;
   for(int i = 1;i <= N;i ++){
      ans += Y.find(i) == Y.find(P[i]);
   }
   cout << ans;
}