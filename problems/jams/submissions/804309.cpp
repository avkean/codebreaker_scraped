#include<bits/stdc++.h>
using namespace std;




const int mxN=100000;

int n,q,p[mxN];
int seg[4*mxN][60];

void build(int node, int l, int r){
    if(l == r){
        for(int i=0;i<60;++i){
            seg[node][i]=1;
            seg[node][i] += (i%p[l]==0);
        }
        return;
    }
    int mid =(l+r)/2;
    build(2*node+1,l,mid);
    build(2*node+2,mid+1,r);
    for(int i=0;i<60;++i){
        seg[node][i] = seg[2*node+1][i] + seg[2*node+2][(i + seg[2*node+1][i])%60];
    }
}

void upd(int node, int l, int r, int pos, int v){
    if(l ==r&&l==pos){
        p[pos]=v;
        for(int i=0;i<60;++i){
            seg[node][i]=1;
            seg[node][i] += (i%v==0);
        }
        return;
    }
    int mid =(l+r)/2;
    if(pos <= mid) upd(2*node+1,l,mid,pos,v);
    else upd(2*node+2,mid+1,r,pos,v);
    for(int i=0;i<60;++i){
        seg[node][i] = seg[2*node+1][i] + seg[2*node+2][(i + seg[2*node+1][i])%60];
    }
}


vector<int> qry(int node, int l, int r, int lo, int hi){
    vector<int> st;
    if(lo <= l && hi >= r){

        for(int i=0;i<60;++i) st.push_back(seg[node][i]);
        return st;
    }
    if(lo > r || hi < l){
        for(int i=0;i<60;++i) st.push_back(-1);
        return st;
    }
    int mid =(l+r)/2;
    vector<int> q1 = qry(2*node+1,l,mid,lo,hi), q2 = qry(2*node+2,mid+1,r,lo,hi);
    if(q1[0]==-1&&q2[0]==-1) return q1;
    if(q1[0]==-1) return q2;
    if(q2[0]==-1) return q1;
    for(int i=0;i<60;++i){
        st.push_back(q1[i] + q2[(i + q1[i])%60]);
    }
    return st;

}


void solve() {
    cin >> n >> q;
    for(int i=0;i<n;++i) cin >> p[i];
    build(0,0,n-1);
    for(int i=0,t,a,b;i<q;++i){
        cin >> t >> a >> b;
        if(t == 1){
            upd(0,0,n-1,a,b);
        }
        else{
            if(a == b) cout << "0\n";
            else cout << qry(0,0,n-1,a,b-1)[0] << "\n";
        }
    }



}



int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    solve();
    return 0;
}


