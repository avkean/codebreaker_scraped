#include<bits/stdc++.h>
using namespace std;
int main(){
   cin.tie(0)->sync_with_stdio(0);
   int R , C;
   cin >> R >> C;

   vector<vector<int>> A(R + 1 , vector<int>(C + 1));

   long long cnt = 0;

   for(int i = 1;i <= R;i ++){
      for(int j = 1;j <= C;j ++){
         char x;
         cin >> x;
         A[i][j] = x == '#';
         cnt += !A[i][j];
      }
   }

   long long ans = 0;
   for(int i = 1;i <= R;i ++){
      int l = 0;
      for(int j = 1;j <= C;j ++){
         if(A[i][j]){
            l = j;
         }
         ans += j - l;
      }
      l = C + 1;
      for(int j = C;j >= 1;j --){
         if(A[i][j]){
            l = j;
         }
         ans += l - j;
      }
   }

   for(int i = 1;i <= C;i ++){
      int l = 0;
      for(int j = 1;j <= R;j ++){
         if(A[j][i]){
            l = j;
         }
         ans += j - l;
      }
      l = R + 1;
      for(int j = R;j >= 1;j --){
         if(A[j][i]){
            l = j;
         }
         ans += l - j;
      }
   }

   cout << ans - cnt * 1LL * 3;
}