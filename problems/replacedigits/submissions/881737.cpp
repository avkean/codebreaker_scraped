#include <bits/stdc++.h>
using namespace std;
static const long long MOD=998244353;
static const int MAXN=200002;
//lazy
struct Node {
    long long val;
    int lazy;
};
Node seg[4*MAXN];
long long pow10[MAXN];
long long ones[MAXN];
int n,T;
void build(int idx,int l,int r) {
    seg[idx].lazy=-1;
    if (l==r) {
        seg[idx].val=1;
        return;
    }
    int mid=(l+r)>>1;
    build(idx<<1,l,mid);
    build(idx<<1|1,mid+1,r);
    int rl=r-mid;
    seg[idx].val=(seg[idx<<1].val*pow10[rl]%MOD+seg[idx<<1|1].val)%MOD;
}
void apply(int idx,int l,int r,int digit) {
    int len=r-l+1;
    seg[idx].val=(digit*ones[len])%MOD;
    seg[idx].lazy=digit;
}
void push(int idx,int l,int r) {
    if (seg[idx].lazy==-1||l==r) return;
    int mid=(l+r)>>1;
    int digit=seg[idx].lazy;
    apply(idx<<1,l,mid,digit);
    apply(idx<<1|1,mid+1,r,digit);
    seg[idx].lazy=-1;
}
void update(int idx,int l,int r,int ql,int qr,int digit) {
    if (qr<l||r<ql) return;
    if (ql<=l&&r<=qr) {
        apply(idx,l,r,digit);
        return;
    }
    push(idx,l,r);
    int mid=(l+r)>>1;
    update(idx<<1,l,mid,ql,qr,digit);
    update(idx<<1|1,mid+1,r,ql,qr,digit);
    int rl=r-mid;
    seg[idx].val=(seg[idx<<1].val*pow10[rl]%MOD+seg[idx<<1|1].val)%MOD;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> T;
    pow10[0]=1;
    for (int i=1;i<=n;i++) pow10[i]=(pow10[i-1]*10)%MOD;
    ones[0]=0;
    for (int i=1;i<=n;i++) ones[i]=(ones[i-1]*10+1)%MOD;
    build(1,1,n);
    while (T--) {
        int L,R,D;
        cin >> L >> R >> D;
        update(1,1,n,L,R,D);
        cout << seg[1].val << "\n";
    }
}