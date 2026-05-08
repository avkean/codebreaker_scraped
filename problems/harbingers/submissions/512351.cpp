#include <bits/stdc++.h>
using namespace std;
using v0 = long long;
struct v1 {
  int v2; v0 v3;
  v1(): v2(0), v3(1e18) {}
  v1(int v4, v0 v5): v2(v4), v3(v5) {}
  v0 operator ()(int v6) {return 1LL*v2*v6+v3;}
  bool operator == (v1 v7) {return v2==v7.v2&&v3==v7.v3;}
};
struct v8 {
  int v9, v10, v11;
  v8 *v12, *v13;
  v1 v14;
  v8(int v15, int v16): v9(v15), v10(v16), v11(v15+v16>>1), v12(NULL) {}
  void v17() {
    if(!v12) {
      v12 = new v8(v9,v11);
      v13 = new v8(v11,v10);
    }
  }
  void v18(v1 v19) {
    bool v20 = v19(v9)<v14(v9), v21 = v19(v11)<v14(v11), v22 = v19(v10)<v14(v10);
    if(v21) swap(v19,v14);
    if(v20==v22||v19==v1()||v10-v9==1) return;
    v17();
    if(v20==v21) v13->v18(v19);
    else v12->v18(v19);
  }
  v0 v23(int v24) {
    if(!v12) return v14(v24);
    if(v24<v11) return min(v14(v24),v12->v23(v24));
    return min(v14(v24),v13->v23(v24));
  }
};
const int v25 = 121010;
v8 *v26[v25<<1];
void v27(v1 v28, int v29, int v30) {
  for(v29+=v25,v30+=v25;v29<v30;v29>>=1,v30>>=1) {
    if(v29&1) v26[v29++]->v18(v28);
    if(v30&1) v26[--v30]->v18(v28);
  }
}
v0 v31(int v32, int v33) {
  v0 v34 = 1e18;
  for(v33+=v25;v33;v33>>=1) v34=min(v34,v26[v33]->v23(v32));
  return v34;
}
int v35[v25], v36[v25], v37;
v0 v38[v25], v39[v25];
int v40[v25], v41[v25];
vector<pair<int,int>> v42[v25];
void v43(int v44, int v45) {
  v35[v44]=v37++;
  for(auto [v46,v47]: v42[v44]) if(v46!=v45) {
    v38[v46]=v38[v44]+v47;
    v43(v46,v44);
  }
  v36[v44]=v37;
}
void v48(int v49, int v50) {
  v39[v49]=v31(v41[v49],v35[v49])+v41[v49]*v38[v49]+v40[v49];
  v27(v1(-v38[v49],v39[v49]),v35[v49],v36[v49]);
  for(auto [v51,v52]: v42[v49]) if(v51!=v50) v48(v51,v49);
}
int main() {
  for(int v53=0;v53<(v25<<1);v53++) v26[v53]=new v8(1,1000000001);
  v27(v1(0,0),0,v25);
  int v54; cin >> v54;
  for(int v55,v56,v57,v58=1;v58<v54;v58++) {
    cin >> v55 >> v56 >> v57;
    v42[v55].push_back({v56,v57});
    v42[v56].push_back({v55,v57});
  }
  for(int v59=2;v59<=v54;v59++) cin>>v40[v59]>>v41[v59];
  v43(1,-1); v48(1,-1);
  for(int v60=2;v60<=v54;v60++) cout<<v39[v60]<<" ";
}