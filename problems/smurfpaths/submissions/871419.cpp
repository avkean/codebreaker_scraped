#include<bits/stdc++.h>
#define LL long long
#define ff first
#define ss second
using namespace std;

const int MAX = 5E5 + 1;

int all = 0;
LL A[MAX] , f[MAX] , lz[4 * MAX];
pair<LL , int> t[4 * MAX];
vector<int> g[MAX] , o = {0};

void toggle(int p){
   all += 1;
   while(p < MAX){
      f[p] += 1;
      p += p&-p;
   }
}

int count(int l , int r){
   int c = 0;
   while(r > 0){
      c += f[r];
      r -= r&-r;
   }
   --l;
   while(l > 0){
      c -= f[l];
      l -= l&-l;
   }
   return c;
}

void build(int u , int l , int r){
   if(l == r){
      t[u] = {A[o[r]] , o[r]};
      return;
   }
   int m = (l + r) / 2;
   build(u * 2 , l , m);
   build(u * 2 + 1 , m + 1 , r);
   t[u] = max(t[u * 2] , t[u * 2 + 1]);
}

void apply(int u , LL x){
   t[u].ff += x;
   lz[u] += x;
}

void push(int u){
   apply(u * 2 , lz[u]);
   apply(u * 2 + 1 , lz[u]);
   lz[u] = 0;
}

pair<LL , int> join(pair<LL , int> x , pair<LL , int> y){
   if(x.first >= y.first){
      return x;
   }
   return y;
}

void erase(int u , int l , int r , int p){
   if(l == r){
      t[u] = {-1E18 , 0};
      return;
   }
   push(u);
   int m = (l + r) / 2;
   if(p <= m){
      erase(u * 2 ,  l , m , p);
   }else{
      erase(u * 2 + 1 , m + 1 , r , p);
   }
   t[u] = join(t[u * 2] , t[u * 2 + 1]);
}

void add(int u , int l , int r , int L , int R , LL x){
   if(l > r || r < L || l > R){
      return;
   }
   if(L <= l && r <= R){
      apply(u , x);
      return;
   }
   push(u);
   int m = (l + r) / 2;
   add(u * 2 , l , m , L , R , x);
   add(u * 2 + 1 , m + 1 , r , L , R , x);
   t[u] = join(t[u * 2] , t[u * 2 + 1]);
}

int main(){
   int N;
   cin >> N;

   LL X;
   cin >> X;

   for(int i = 1;i <= N;i ++){
      cin >> A[i];
   }

   for(int i = 1;i < N;i ++){
      int u , v;
      cin >> u >> v;
      g[u].emplace_back(v);
      g[v].emplace_back(u);
   }

   int m = 0;
   vector<int> in(N + 1) , out(N + 1);
   function<void(int , int)> dfs = [&](int u , int P){
      in[u] = ++m;
      o.emplace_back(u);
      for(int v : g[u]){
         if(v != P){
            dfs(v , u);
         }
      }
      out[u] = m;
   };
   dfs(1 , 1);
   build(1 , 1 , N);

   auto get = [&](){
      while(t[1].ff >= X){
         toggle(in[t[1].ss]);
         erase(1 , 1 , N , in[t[1].ss]);
      }
   };

   auto query = [&](int v){
      int down = count(in[v] , out[v]);
      int up = all - down;
      return 1LL * down * 1LL * up;
   };

   get();

   int Q;
   cin >> Q;
   while(Q--){
      int T;
      cin >> T;
      if(T == 1){
         int S;
         cin >> S;
         LL C;
         cin >> C;
         add(1 , 1 , N , in[S] , out[S] , +C);
         get();
      }else{
         int Y;
         cin >> Y;
         cout << query(Y) << '\n';
      }
   }
}
