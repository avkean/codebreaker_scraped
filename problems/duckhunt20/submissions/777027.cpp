#include <bits/stdc++.h>
using namespace std;
#define int long long
inline signed readInt() {
    int x = 0;
    char ch = getchar();
    while (ch < '0' || ch > '9') ch = getchar_unlocked();
    while (ch >= '0' && ch <= '9'){
		x = (x << 3) + (x << 1) + ch - '0';
		ch = getchar_unlocked();
	}
    return x;
}
struct node {
    int s, e;
    int m;
    int sum;
    int k;
    int stair;
    vector<int> sumeachbit;
    node *l, *r;
    node (int _s, int _e, int a[], int _k) {
        s=_s;
        e=_e;
        m=(s+e)/2;
        k=_k;
        if (s==e) {sum=a[s];stair=a[s];if ((s&1)>0)sumeachbit.push_back(a[s]);else sumeachbit.push_back(0);}
        else {
            l = new node(s, m,a,k-1);
            r = new node(m+1,e,a,k-1);
            sum=l->sum+r->sum;
            stair=l->stair+r->stair+r->sum*(m-s+1);
            for (int i = 0; i < k-1; i++) {
                sumeachbit.push_back(l->sumeachbit[i]+r->sumeachbit[i]);
            }
            //then now we see whether the left half or right half
            if ((s&(1<<(k-1)))>0)sumeachbit.push_back(l->sum);
            else sumeachbit.push_back(r->sum);
        }
    }
    int eval_stair(int x) {
        int ans=stair;
        for (int i = 0; i < k; i++) {
            if ((x&(1<<i))>0) {
                ans+=(1<<i)*(sum-sumeachbit[i]);
                ans-=(1<<i)*(sumeachbit[i]);
            }
        }
        return ans;
    }
    pair<int,int> query(int x, int y, int a) {
        if (y<s or s>e) return {0,0};
        if (x<=s and y>=e) {return {sum,eval_stair(a%(1<<k))};}
        if (y<=m) {
            if ((a&(1<<(k-1)))>0) return r->query(x+(1<<(k-1)),y+(1<<(k-1)),a);
            else return l->query(x,y,a);
        }
        if (x>=m+1) {
            if  ((a&(1<<(k-1)))>0) return  l->query(x-(1<<(k-1)),y-(1<<(k-1)),a);
            else return r->query(x,y,a);
        }
        if ((a&(1<<(k-1)))>0) {
            pair<int,int> left=r->query(x+(1<<(k-1)),m+(1<<(k-1)),a),right=l->query(m+1-(1<<(k-1)), y-(1<<(k-1)),a);
            return {left.first+right.first,left.second+right.second+right.first*(m-x+1)};
        }
        else {
            pair<int,int> left=l->query(x,m,a),right=r->query(m+1,y,a);
            return {left.first+right.first,left.second+right.second+right.first*(m-x+1)};
        }
    }
    void upd(int n, int p) {
        for (int i = 0; i < k; i++) if (((1<<i)&n)>0) sumeachbit[i]+=p;
        if (s==e) {sum+=p;stair+=p;return;}
        if (n<=m) l->upd(n,p);else r->upd(n,p);
        sum=l->sum+r->sum;
        stair=l->stair+r->stair+r->sum*(m-s+1);
    }
}*root;

signed main() {

    int n = readInt();
    int k;
    for (int i = 0;i<=19; i++) if ((1<<i)==n) k=i;
    int q = readInt();
    int a[n]; for (int i = 0; i < n; i++) a[i]=readInt();
    root =  new node(0,n-1,a,k);
    int xorval=0;
    while (q--) {
        int a = readInt();
        if (a==1) {int x=readInt(); xorval^=x;}
        else if (a==2) {
            int x,y; x = readInt(); y = readInt();
            cout << root->query(x,y,xorval).first << '\n';
        }
        else if (a==3){
            int x,y; x = readInt(); y = readInt();
            cout << root->query(x,y,xorval).second << '\n';
        }
        else {
            int x,y; x = readInt(); y =readInt();
            x=x^xorval;
            root->upd(x,y-root->query(x,x,0).first);
        }
    }
}