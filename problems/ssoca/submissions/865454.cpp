#include <bits/stdc++.h>
using namespace std;


int main() {
  
   int n, q;
   cin >> n >> q;

   vector<int> A(n);
   for(int i = 0; i < n; i++){
      cin >> A[i];
   }
   long long sum = 0;
   vector<long long> p(n+1, 0);
   for(int i = 1; i <= n; i++ ){
      p[i] = p[i-1] + A[i-1];
      sum += A[i-1];

   }

   while(q--){
      int l, r;
      cin >> l >> r;

    
      long long ans;
      ans = p[r%n+1] - p[0] + p[n] - p[l%n];
      int x;
      x = (r/n) - (l/n) - 1;

      ans += x*sum;
     
    cout << ans << '\n';
        

   }

     



    return 0;
}