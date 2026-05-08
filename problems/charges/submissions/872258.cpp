#include<bits/stdc++.h>
using namespace std;
int main(){
   int N , Q;
   cin >> N >> Q;

   vector<int> P(N + 1) , val(N + 1);

   iota(P.begin() , P.end() , 0);

   function<int(int)> find = [&](int u){
      if(u == P[u]){
         return u;
      }

      int pa = find(P[u]);
      val[u] ^= val[P[u]];
      return P[u] = pa;
   };

   function<int(int)> find_val = [&](int u){
      find(u);
      return val[u];
   };

   function<bool(int , int)> same = [&](int u , int v){
      return find(u) == find(v);
   };

   function<void(int , int , int)> join = [&](int u , int v , int w){
      int pu = find(u);
      int pv = find(v);

      if(pu != pv){
         if(val[u] ^ val[v] ^ w){
            val[pv] = 1; 
         }
         P[pv] = pu;
      }
   };


   while(Q--){
      char T;
      int A , B;
      cin >> T >> A >> B;

      if(T == 'Q'){
         cout << (same(A , B) ? find_val(A) == find_val(B) ? 'R' : 'A' : '?') << '\n';
      }else{
         join(A , B , T == 'A');
      }
      
   }
}