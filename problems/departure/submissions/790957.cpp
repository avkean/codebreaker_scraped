#include<bits/stdc++.h>
using namespace std;
#define int long long
#define inf (int)2e12
#define _ <<' '<<
#define nl '\n'

const int N = 1e6;
int s[N], e[N], l[N], a[N], b[N];

struct frac{
   int p, q;
};

bool operator == (frac f1, frac f2){
   int g = gcd(f1.p, f1.q);
   f1.p /= g;
   f1.q /= g;

   g = gcd(f2.p, f2.q);
   f2.p /= g;
   f2.q /= g;

   return f1.p == f2.p and f1.q == f2.q;
}

bool operator < (frac f1, frac f2){
   return f1.p * f2.q < f2.p * f1.q;
}

struct line{
   frac m, c;
   int i;

   frac yval(int x){
      return {s[i] - x, e[i] - s[i]};
   }
};

frac xval(line ln1, line ln2){
   auto [m1, c1, i1] = ln1;
   auto [m2, c2, i2] = ln2;

   int l1 = s[i1], r1 = e[i1];
   int l2 = s[i2], r2 = e[i2];
   int s1 = r1 - l1, s2 = r2 - l2;

   int n = l2 * s1 - l1 * s2;
   int d = s1 - s2;

   return d > 0 ? frac{n, d} : frac{-n, -d};
}

void solve(vector<int>& bus, vector<int>& q){
   int n = bus.size();
   int m = q.size();

   sort(bus.begin(), bus.end(), [&](int x, int y){
      return s[x] < s[y];
   });

   sort(q.begin(), q.end(), [&](int x, int y){
      return l[x] < l[y];
   });

   for(int i = 0, j = 0, d = 0, p = 0; j < m; d++){
      vector<int> v;

      while(i < n and s[bus[i]] <= p){
         v.push_back(bus[i]);
         i++;
      }

      sort(v.begin(), v.end(), [&](int x, int y){
         return e[x] - s[x] < e[y] - s[y];
      });

      deque<line> cht;

      for(int k : v){
         p = max(p, e[k]);
         line l = {{-1, e[k]-s[k]}, {s[k], e[k]-s[k]}, k};

         while(!cht.empty() and cht.back().m == l.m and cht.back().c < l.c or cht.size() >= 2 and xval(cht.back(), l) < xval(cht.back(), cht[cht.size()-2])) cht.pop_back();
         if(cht.empty() or !(cht.back().m == l.m)) cht.push_back(l);
      }

      while(j < m and l[q[j]] <= p){
         int x = l[q[j]];
         while(cht.size() >= 2 and cht[0].yval(x) < cht[1].yval(x)) cht.pop_front();
         int k = cht.front().i;

         int aa = d * (e[k] - s[k]) + x - s[k];
         int bb = e[k] - s[k];
         int g = gcd(aa, bb);
         aa /= g;
         bb /= g;

         a[q[j]] = aa;
         b[q[j]] = bb;
         j++;
      }
   }
}

void solve(){
   int n, m;
   cin>>n>>m;

   vector<int> b1, b2, q1, q2;

   for(int i = 0; i < n; i++){
      cin>>s[i]>>e[i];
      
      if(e[i] > 0 and s[i] < e[i]) b1.push_back(i);
      if(e[i] < 0 and e[i] < s[i]){
         s[i] = -s[i];
         e[i] = -e[i];
         b2.push_back(i);
      }
   }

   for(int i = 0; i < m; i++){
      cin>>l[i];

      if(l[i] > 0) q1.push_back(i);
      else{
         q2.push_back(i);
         l[i] = -l[i];
      }
   }

   solve(b1, q1);
   solve(b2, q2);

   for(int i = 0; i < m; i++) cout<<a[i] _ b[i]<<nl;
}

signed main(){
   ios_base::sync_with_stdio(0);
   cin.tie(NULL);cout.tie(NULL);

   int t = 1;
   //cin>>t;
   while(t--) solve();

   return 0;
}