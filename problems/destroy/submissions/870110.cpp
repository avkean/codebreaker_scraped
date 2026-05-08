#include<bits/stdc++.h>
#define LL long long
using namespace std;
int main(){
   cin.tie(0)->sync_with_stdio(0);
   int N;
   cin >> N;

   vector<LL> B(N + 1);
   for(int i = 1;i <= N;i ++){
      cin >> B[i];
   }

   vector<vector<int>> g(N + 1);
   for(int i = 1;i < N;i ++){
      int u , v;
      cin >> u >> v;
      g[u].emplace_back(v);
      g[v].emplace_back(u);
   }


   vector<LL> dp(N + 1) , bst(N + 1) , bstP(N + 1) , F(N + 1);


   function<void(int , int)> dfs = [&](int u , int P){
      vector<int> gp , gbst , gf;
      for(int v : g[u]){
         if(v != P){
            dfs(v , u);
            bst[u] = max(bst[u] , bst[v]);
            dp[u] = max(dp[u] , dp[v]);
            bstP[u] = max(bstP[u] , bstP[v]);
            F[u] = max(F[u] , F[v] + B[u]);
            
            gp.emplace_back(v);
            gbst.emplace_back(v);
            gf.emplace_back(v);

            sort(gp.begin() , gp.end() , [&](int x , int y){
               return bstP[x] > bstP[y];
            });

            sort(gbst.begin() , gbst.end() , [&](int x , int y){
               return bst[x] > bst[y];
            });

            sort(gf.begin() , gf.end() , [&](int x , int y){
               return F[x] > F[y];
            });

            while((int)gp.size() > 3){
               gp.pop_back();
            }

            while((int)gbst.size() > 3){
               gbst.pop_back();
            }

            while((int)gf.size() > 3){
               gf.pop_back();
            }
         }
      }

      bst[u] += B[u];
      bst[u] = max(0LL , bst[u]);

      
      if((int)gbst.size() > 1){
         dp[u] = max(dp[u] , bstP[gp[0]] + bstP[gp[1]]);
         bstP[u] = max(bstP[u] , bst[gbst[0]] + B[u] + bst[gbst[1]]);
      }
      
      bstP[u] = max(bstP[u] , bst[u]);

      F[u] = max(F[u] , bstP[u]);
      
      
      for(int x = 0;x < (int)gp.size();x ++){
         
         int z = 0;
         while(z < (int)gbst.size() && gbst[z] == gp[x]){
            ++z;
         }
         
         F[u] = max(F[u] , bstP[gp[x]] + B[u] + (z == (int)gbst.size() ? 0LL : bst[gbst[z]]));
         
      }  

      dp[u] = max(dp[u] , F[u]);
      
      for(int x = 0;x < (int)gf.size();x ++){
         
         int z = 0;
         while(z < (int)gbst.size() && gbst[z] == gf[x]){
            ++z;
         }

         dp[u] = max(dp[u] , F[gf[x]] + B[u] + (z == (int)gbst.size() ? 0LL : bst[gbst[z]]));

      }
      
      for(int x = 0;x < (int)gbst.size();x ++){


         int z = 0;
         while(z < (int)gp.size() && gp[z] == gbst[x]){
            ++z;
         }

         dp[u] = max(dp[u] , bst[gbst[x]] + B[u] + (z == gp.size() ? 0LL : bstP[gp[z]]));


         for(int y = x + 1;y < (int)gbst.size();y ++){

            int z = 0;
            while(z < (int)gp.size() && (gp[z] == gbst[x] || gp[z] == gbst[y])){
               ++z;
            }

            dp[u] = max(dp[u] , bst[gbst[x]] + B[u] + bst[gbst[y]] + (z == gp.size() ? 0LL : bstP[gp[z]]));
         }
      }
      

   };

   dfs(1 , 1);

   cout << dp[1] << '\n';

}