#include <bits/stdc++.h>
using namespace std;
#define int long long
class DSU {
    vector<int> parent, size;
    bool dog;
    int target;
    bool cat;
public:
    DSU(int n) {
        parent.resize(n+1);
        size.resize(n+1);
        for (int i = 0; i < n; i++) {
            parent[i] = i;
            size[i] = 1;
        }
        dog = false;
        cat = false;
        target=0;
    }

    int find(int i) {
        return (parent[i] == i) ? i : (parent[i] = find(parent[i]));
    }

void unite(int a, int b) {
//    cerr<<a<<' '<<b<<endl;
    if(a == target || b == target)dog = 1;
    a = find(a);
    b = find(b);
 //   cerr<<"uniting "<<a<<' '<<b<<endl;
    if (a != b) {
        if (size[a] < size[b])
            swap(a, b);
        parent[b] = a;
        size[a] += size[b];
    } else size[a]++;
}
int ansqn(int f){
  if(!dog)return 0;
  f = find(f);
  return size[f];
}
void special(int a,int b){
  //cerr<<a<<' '<<b<<endl;
    a = find(a);
    b = find(b);
    int something = find(target);
    
   // cerr<<size[a]<<' '<<size[b]<<' '<<a<<' '<<b<<endl;
  //  dog = 1;
        if (size[a] < size[b])
            swap(a, b);
        parent[b] = a;
        size[a] += size[b];
        if(!cat)size[a]--;
    cat = true;

}
void evenMoreSpecial(int a){
  dog = 1;
  a = find(a);
  if(size[a] > 1)size[a]++;
}
void setval(int a){
  target = a;
  return;
}
};





int32_t main() 
{ios_base::sync_with_stdio(0);cin.tie(0);

int n,m,k; cin>>n>>m>>k;
vector<int> active(m+2);
DSU dsu(m);
dsu.setval(k);
while(n--){
  int a; cin>>a;

  if(active[a])dsu.unite(a,a);
  else{active[a] = 1;
  
  if(a == k-1 || a == k+1){
      if(a != 1){
    if(active[a-1]){ dsu.unite(a-1,a);
  //  cout<<'l';
    }
  }
  if(a != m){
    if(active[a+1]){ dsu.unite(a+1,a);
   // cout<<'h';
    }
  }
  
    if(!active[k])
    dsu.special(a,k);
  } else if(a == k){
    if(!active[a-1] && !active[a+1])
    dsu.evenMoreSpecial(a);
    else if(active[a-1]){
      dsu.unite(k,a-1);
    } else dsu.unite(k,a+1);
  }
  
  else{
  if(a != 1){
    if(active[a-1]){ dsu.unite(a-1,a);
  //  cout<<'l';
    }
  }
  if(a != m){
    if(active[a+1]){ dsu.unite(a+1,a);
   // cout<<'h';
    }
  }
  }
  }
  int garbo = dsu.ansqn(k);
  //if(garbo > 1)
  cout<<garbo<<' ';
  //else cout<<0<<' ';

}



    return 0;
}