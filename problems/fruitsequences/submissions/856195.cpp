#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll,ll> pll;

#define T(x) (x >= 0 ? ((x)*(x-1))/2 : 0)

void d(stack<pll> S){
  while(!S.empty()){
    cout << "(" << S.top().first << ", " << S.top().second << ")" << ' ';
    S.pop();
  }
}


int main() 
{
    ll N;
    string S;
    cin >> N >> S;
    
    
    stack<pll> ST;
    
    ll numOnes = 0, numZeroes = 0, ans = 0, maxN = 0, inc = 0;
    
    for (ll i = 0; i < N; ++i){
      
      if ((ll)S[i] == 48){
        numZeroes++; numOnes = 0; ans += inc - T(maxN);
        //cout << "Z " << inc - T(maxN) << ' ' << maxN << endl;
        
        //cout << numOnes << ' ' << numZeroes << endl;
        continue;
      }
      numOnes++;
      maxN = max(maxN, numOnes);
      
      ll temp = 0;
      while (!ST.empty() && ST.top().first <= numOnes){
        temp += ST.top().second;
        inc -= ST.top().first*ST.top().second;
        ST.pop();
      }
      ST.push(make_pair(numOnes, temp + numZeroes + 1));
      
      inc += numOnes*(temp + numZeroes + 1);
      //cout << "O " << inc - T(maxN) << ' ' << maxN << endl;
      //d(ST);
      //cout << endl;
      numZeroes = 0;
      //cout << numOnes << ' ' << numZeroes << endl;
      ans += inc - T(maxN);

    }
    cout << ans;
    
    
    
    return 0;
}