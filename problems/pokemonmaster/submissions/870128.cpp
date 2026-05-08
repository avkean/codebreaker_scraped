#include<bits/stdc++.h>

#include <ext/pb_ds/assoc_container.hpp>

#include <ext/pb_ds/tree_policy.hpp>

#define mp make_pair

using namespace std;

using namespace __gnu_pbds;

typedef pair<int, int> pii;

typedef tree<pii, null_type, less<pii>, rb_tree_tag, tree_order_statistics_node_update> OST;

const int N_MAX = 2e5 + 2 , LOG = 17;

int R , C , Q , Time = 0;

int dx[4] = {-1 , 1 , 0 , 0};

int dy[4] = {0 , 0 , 1 , -1};

vector<int> a(N_MAX) , in(N_MAX) , out(N_MAX) , nxt(N_MAX) , on(N_MAX) , pp(N_MAX) , parent(N_MAX) , ord = {0};

vector<vector<int>> L , P , gp(N_MAX) , id_to;

vector<pair<int , int>> id_back(N_MAX);

int st[N_MAX][LOG] , up[N_MAX][LOG];

set<int> id[N_MAX];

OST t[N_MAX];

int fnd(int u){

   return (u == pp[u] ? u : pp[u] = fnd(pp[u]));

}

void unite(int u , int v){

   int root_v = fnd(v);

   if(root_v != u){

      parent[root_v] = pp[root_v] = u;

   }

}

void dfs(int u){

   in[u] = ++Time;

   ord.push_back(u);

   for(int x : gp[u]){

      dfs(x);

   }

   out[u] = Time;

}

void add(int x, int y , int z) {

   for (int i = x; i < N_MAX; i+=i&(-i)) {

      if(z == 1){

         t[i].insert(make_pair(y , x));

      }else{

         t[i].erase(make_pair(y , x));

      }

   }

}

int get(int x, int y) {

   int res = 0;

   for (int i = x; i > 0; i-=i&(-i)) {

      res += t[i].order_of_key(make_pair(y + 1 , 0));

   }

   return res;

}

void replace(int pos , int val){

   add(pos, nxt[pos], -1);

   nxt[pos] = val;

   add(pos , val , 1);

}

int solve(int x1, int y1, int x2, int y2) {

   return get(x2, y2) - get(x1 - 1, y2) - get(x2, y1 - 1) + get(x1 - 1, y1 - 1);

}

int count(int L , int R){

   return solve(L, R+1, R, N_MAX - 1);

}

int main(){

	std::ios_base::sync_with_stdio(false),cin.tie(0),cout.tie(0);    cin >> R >> C >> Q;

   L.resize(R + 1);

   id_to.resize(R + 1);

   int ID = 0;

   vector<pair<int , int>> inc;

   for(int i = 1;i <= R;i ++){

      L[i].resize(C + 1);

      id_to[i].resize(C + 1);

      for(int j = 1;j <= C;j ++){

         id_to[i][j] = ++ID;

         id_back[ID] = {i , j};

         cin >> L[i][j];

         inc.push_back({L[i][j] , id_to[i][j]});

      }

   }

   P.resize(R + 1);

   for(int i = 1;i <= R;i ++){

      P[i].resize(C + 1);

      for(int j = 1;j <= C;j ++){

         cin >> P[i][j];

      }

   }

   sort(inc.begin() , inc.end());

   for(int i = 1;i <= ID;i ++){

      parent[i] = pp[i] = i;

   }

   for(int i = 0;i < ID;i ++){

      int x , y;

      x = id_back[inc[i].second].first;

      y = id_back[inc[i].second].second;

      for(int k = 0;k < 4;k ++){

         int to_x = x + dx[k];

         int to_y = y + dy[k];

         if(1 <= to_x && to_x <= R && 1 <= to_y && to_y <= C){

            if(L[to_x][to_y] < inc[i].first){

               unite(inc[i].second , id_to[to_x][to_y]);

            }

         }

      }

   }

   int root;

   for(int i = 1;i <= ID;i ++){

      if(parent[i] == i){

         root = i;

      }else{

         gp[parent[i]].push_back(i);

      }

      up[i][0] = parent[i];

      st[i][0] = L[id_back[parent[i]].first][id_back[parent[i]].second];

   }

   for(int bit = 1;bit < LOG;bit ++){

      for(int i = 1;i <= ID;i ++){

         up[i][bit] = up[up[i][bit - 1]][bit - 1];

         st[i][bit] = max(st[i][bit - 1] , st[up[i][bit - 1]][bit - 1]); 

      }

   }

   dfs(root);

   vector<pair<int , int>> by_in;

   for(int i = 1;i <= ID;i ++){

      by_in.push_back({in[i] , P[id_back[i].first][id_back[i].second]});

   }

   sort(by_in.begin() , by_in.end());

   for(int i = 0;i < ID;i ++){

      a[i + 1] = by_in[i].second;

   }

   for(int i = 1;i <= ID;i ++){

      id[a[i]].insert(i);

   }

   for(int i = 1;i < N_MAX;i ++){

      id[i].insert(ID + 1);

   }

   for(int i = 1;i <= ID;i ++){

      nxt[i] = *id[a[i]].upper_bound(i);

      add(i , nxt[i] , 1);

   }

   for(int i = 1;i <= Q;i ++){

      int type , X , Y;

      cin >> type >> X >> Y;

      swap(X , Y);

      if(type == 1){

         int p;

         cin >> p;

         Y = in[id_to[X][Y]];

         auto it = id[a[Y]].lower_bound(Y);

         if(it != id[a[Y]].begin()){

            replace(*prev(it) , *next(it));

         }

         id[a[Y]].erase(Y);

         id[p].insert(Y);

         it = id[p].lower_bound(Y);

         if(it != id[p].begin()){

            replace(*prev(it) , Y);

         }

         replace(Y , *next(it));

         a[Y] = p;

      }else{

         int l;

         cin >> l;

         if(L[X][Y] > l){

            cout << 0 << endl;

            continue;

         }

         int pos = id_to[X][Y];

        // cout << X << " " << Y << " " << pos << endl;

        // cout << st[pos][0] << endl;

         for(int bit = LOG - 1;bit >= 0;bit--){

            if(st[pos][bit] <= l){

               pos = up[pos][bit];

            }

         }

         //cout << "POS: " << pos << " " << in[pos] << " " << out[pos] << endl;

         //cout << X << " " << Y << " " << pos << endl;

         cout << count(in[pos] , out[pos]) << endl;

      }

   }

}