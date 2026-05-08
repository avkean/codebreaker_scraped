#include<bits/stdc++.h>
using namespace std;
#define int long long

/*
    key pointers:
    1 indexed
    return causes code to go back to the exact line it was called 
*/

struct SegmentTree
{
    vector<int> st;

    SegmentTree(int n)
    {
        st.assign(4*n, 0);
    }
    
    void build(int idx, int l, int r)
    {
        //base case:
        if (l==r)
        {
            cin>>st[idx];
            return;
        }
        int mid = (l+r)/2;
        build(idx * 2, l, mid);
        build(idx*2+1, mid+1, r);
        st[idx] = st[idx*2]+st[idx*2+1];
    }

    //sum update
    void range_update(int idx, int l, int r, int ql, int qr, int val)
    {
        if (st[idx] == 0){
            return;
        }
        //base case
        if (l == r)
        {
            st[idx] /= val;
            return;
        }
        int mid = (l+r)/2;
        if (ql <= mid) range_update(idx*2, l, mid, ql, qr, val);
        if (qr > mid) range_update(idx*2+1, mid+1,r,ql,qr,val);
        st[idx] = st[idx*2] + st[idx*2+1];
    }

    void point_update(int idx, int l, int r, int pos, int val)
    {
        if (l == r){//base case
            st[idx] = val;
            return;
        }
        int mid = (l + r)/2;
        if (pos > mid){//go right side
            point_update(idx*2+1, mid+1, r, pos, val);
        }
        else {// go left side
            point_update(idx*2, l, mid, pos, val);
        }
        st[idx] = st[idx*2] + st[idx*2+1];
        return;
    }

    //sum query
    int query(int idx, int l, int r, int ql, int qr)
    {
        if (ql <= l and r <= qr)
        {
            return st[idx];
        }

        int mid = (l+r)/2;
        int res = 0;
        if (ql <= mid) res += query(idx*2, l, mid, ql, qr);
        if (qr > mid) res += query(idx*2+1, mid+1,r,ql,qr);
        return res;
    }
};

int32_t main()
{
    cin.tie(0);
    ios::sync_with_stdio(0);
    int n, q; cin >> n >> q;
    SegmentTree segtree(n);
    segtree.build(1, 1, n);
    while(q--)
    {
        int x, y, z; cin >> x >> y >> z;
        if (x == 0){//spray
            int k; cin >> k;
            segtree.range_update(1, 1, n, y + 1, z + 1, k);
        }
        else if (x == 1){//update
            segtree.point_update(1, 1, n, y + 1, z);
        }
        else if (x == 2){//query
            int ans = segtree.query(1, 1, n, y + 1, z + 1);
            cout << ans << '\n';
        }
    }
    return 0;
}