#include <bits/stdc++.h>
#define endl '\n'
#define int long long
#define fi first
#define se second
#define pb push_back
using namespace std;

const int maxn = 1e5 + 6;
int st[4*maxn + 5], lazy[4*maxn + 5];

void build(int id, int l, int r, vector<int> &a){
    lazy[id] = 0;
    if (l == r){
        st[id] = a[l];
        return;
    }
    int mid = (l + r)/2;
    build(id*2, l, mid, a);
    build(id*2+1, mid+1, r, a);
    st[id] = st[id*2] + st[id*2+1];
}

void down(int id, int l, int r){
    if (lazy[id] != 0){
        int mid = (r + l)/2;
        st[id*2] += lazy[id]*(mid - l + 1);
        st[id*2+1] += lazy[id]*(r - mid);
        lazy[id*2] += lazy[id];
        lazy[id*2+1] += lazy[id];
        lazy[id] = 0;
    }
}

void update(int id, int l, int r, int ul, int ur, int val){
    if (l > ur || r < ul) return;
    if (ul <= l && r <= ur){
        st[id] += val*(r - l + 1);
        lazy[id] += val;
        return;
    }
    down(id, l, r);
    int mid = (l + r)/2;
    update(id*2, l, mid, ul, ur, val);
    update(id*2+1, mid+1, r, ul, ur, val);
    st[id] = st[id*2] + st[id*2+1];
}

int get(int id, int l, int r, int ul, int ur){
    if (l > ur || r < ul) return 0;
    if (ul <= l && r <= ur){
        return st[id];
    }
    down(id, l, r);
    int mid = (l + r)/2;
    return get(id*2, l, mid, ul, ur) + get(id*2+1, mid+1, r, ul, ur);
}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    int t = 1;
    // cin >> t;
    while(t--){
        // code goes here
        int n;
        cin >> n;
        vector<int> a(n+1, 0);
        for (int i = 1; i <= n; i++){
            cin >> a[i];
        }
        build(1, 1, n, a);
        int q;
        cin >> q;
        while(q--){
            int ti, a, b, c;
            cin >> ti >> a >> b;
            a++;
            b++;
            if (ti == 0){
                cout << get(1, 1, n, a, b) << endl;
            }
            else{
                int val;
                cin >> val;
                update(1, 1, n, a, b, val);
            }
        }
    }
}