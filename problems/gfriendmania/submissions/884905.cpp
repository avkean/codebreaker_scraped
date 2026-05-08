#include <bits/stdc++.h>
using namespace std;
const int MAXN=800005;
int n,q;
int arr[200005];
int bit[MAXN];
vector<int> vals;
void update(int idx,int val) {
    while (idx<=(int)vals.size()) {
        bit[idx]+=val;
        idx+=idx&-idx;
    }
}
int query(int idx) {
    int sum=0;
    while (idx>0) {
        sum+=bit[idx];
        idx-=idx&-idx;
    }
    return sum;
}
int rangeQuery(int l,int r) {
    return query(r)-query(l-1);
}
int getIndex(int x) {
    return lower_bound(vals.begin(),vals.end(),x)-vals.begin()+1;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> q;
    vector<tuple<char,int,int>> queries;
    for (int i=1;i<=n;i++) {
        cin >> arr[i];
        vals.push_back(arr[i]);
    }
    for (int i=1;i<=q;i++) {
        char type;
        int a,b;
        cin >> type >> a >> b;
        queries.push_back({type,a,b});
        if (type == '!') {
            vals.push_back(b);
        }
        else {
            vals.push_back(a);
            vals.push_back(b);
        }
    }
    sort(vals.begin(),vals.end());
    vals.erase(unique(vals.begin(),vals.end()),vals.end());
    for (int i=1;i<=n;i++) update(getIndex(arr[i]),1);
    for (auto [type,a,b] : queries) {
        if (type=='!') {
            update(getIndex(arr[a]),-1);
            arr[a]=b;
            update(getIndex(arr[a]),1);
        }
        else {
            int l=lower_bound(vals.begin(),vals.end(),a)-vals.begin()+1;
            int r=upper_bound(vals.begin(),vals.end(),b)-vals.begin();
            if (l>r) cout << 0 << "\n";
            else cout << rangeQuery(l,r) << "\n";
        }
    }
}