#include <bits/stdc++.h>
#define endl '\n'
#define int long long
#define fi first
#define se second
#define pb push_back
using namespace std;

const int maxn = 1e6 + 5, inf = 1e18 + 7;

struct line{
    int a, b;

    line(): a(0), b(inf){}
    line(int a, int b): a(a), b(b){}
    int val(int x){
        return a*x + b;
    }
};

struct Node{
    line cl;
    Node *l = nullptr, *r = nullptr;

    Node(){}
    Node(int a, int b): cl(line(a, b)){}
    int val(int x){
        return cl.val(x);
    }
};

struct tree{
    int l, r;
    Node* root = nullptr;

    tree(int l, int r): l(l), r(r) {}

    void add_line(Node* &node, int l, int r, line nl){
        if (!node) {
            node = new Node(nl.a, nl.b);
            return;
        }
        int mid = (l + r)/2;

        bool lo = nl.val(l) < node->cl.val(l);
        bool avg = nl.val(mid) < node->cl.val(mid);

        if (avg) swap(nl, node->cl);
        if (l == r) return;

        if (lo != avg) add_line(node->l, l, mid, nl);
        else add_line(node->r, mid + 1, r, nl);
    }

    int get_val(Node* node, int l, int r, int x){
        if (!node) return inf;

        int res = node->cl.val(x);
        if (l == r) return res;

        int mid = (l + r)/2;
        if (x <= mid) return min(res, get_val(node->l, l, mid, x));
        return min(res, get_val(node->r, mid+1, r, x));
    } 

    void add(int a, int b){
        add_line(root, l, r, line(a, b));
    }

    int get(int x){
        return get_val(root, l, r, x);
    }
};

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
        vector<int> a(n), dp(n+1, 0), suf(n+1, 0);
        for (int i = 0; i < n; i++){
            cin >> a[i];
        }
        suf[0] = a[0];
        for(int i = 1; i < n; i++){
            suf[i] = max(suf[i-1], a[i]);
        }
        tree lichao(0, n+5);
        for (int i = n-1; i >= 0; i--){
            lichao.add(suf[i], dp[i+1]);
            dp[i] = lichao.get(n-i);
        }
        cout << dp[0];
    }
}