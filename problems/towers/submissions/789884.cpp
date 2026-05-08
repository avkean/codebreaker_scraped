#include<bits/stdc++.h>;
using namespace std;


const int mxN=1e5;
int n, mp[mxN];
pair<int, int>  dp[mxN], seg[4*mxN];
pair<long long, int> h[mxN];
long long d;


int ub1(int indx){
    // find last element j where h[j] - x <= d
    int l =indx+1, r=n-1, mid,ans=indx;
    while(l<=r){
        mid = (l+r)/2;
        if(h[mid].first-h[indx].first<d){
            ans = mid;
            l = mid + 1;
        }
        else{
            r = mid - 1;
        }
    }
    return ans;
}

int ub2(int indx){
    // find first element j where x - h[j] <= d
    int l=0, r = indx - 1, mid, ans=indx;
    while(l<=r){
        mid = (l+r)/2;
        if(h[indx].first-h[mid].first<d){
            ans = mid;
            r = mid - 1;
        }
        else{
            l = mid + 1;
        }
    }
    return ans;
}

void upd(int node, int l, int r, int t, int v){
    if(l == r&& r == t){
        seg[node].first = v;
        seg[node].second = t;
        return;
    }
    int mid = (l+r)/2;
    if(t <= mid){
        upd(2*node+1,l,mid,t,v);
    }
    else{
        upd(2*node+2,mid+1,r,t,v);
    }
    if(seg[2*node+1].first >= seg[2*node+2].first){
        seg[node] = seg[2*node+1];
    }
    else {
        seg[node] = seg[2*node+2];
    }
}

pair<int,int> qry(int node, int l, int r, int low, int high){
    if(low <= l && high >= r){
        return seg[node];
    }
    if(l > high || r < low){
        return {0,-1};
    }
    int mid = (l+r)/2;
    pair<int,int> a1 = qry(2*node+1,l,mid,low,high), a2 = qry(2*node+2,mid+1,r,low,high);

    if(a1.first >= a2.first) return a1;
    return a2;
}

void build(int node, int l, int r){
    if(l == r){
        seg[node].first = 0;
        seg[node].second = -1;
        return;
    }
    int mid = (l+r)/2;
    build(2*node+1,l,mid);
    build(2*node+1,mid+1,r);
    seg[node] = seg[2*node+1];
    return;

}



void solve() {
    cin >>n >> d;
    for(int i=0;i<n;++i){
        cin >> h[i].first;
        h[i].second = i;
    }
    build(0,0,n-1);
    sort(h,h+n);
    for(int i=0;i<n;++i){
        mp[h[i].second] = i;
    }
    int mx = 1, currIndx=0;
    dp[0].first = 1;
    dp[0].second = -1;
    upd(0,0,n-1,mp[0], 1);
    for(int i=1;i<n;++i){
        int lptr = ub2(mp[i]) - 1;
        int rptr = ub1(mp[i]) + 1;
        // valid range is [0, lptr] U [rptr, n-1]
        pair<int,int> a1 = qry(0,0,n-1,0,lptr), a2 = qry(0,0,n-1,rptr,n-1);
        if(a1.first >= a2.first){
            dp[i].first = a1.first + 1;
            if(a1.second != -1) dp[i].second = h[a1.second].second;
            else dp[i].second = -1;
        }
        else{
            dp[i].first = a2.first+1;
            if(a2.second != -1) dp[i].second = h[a2.second].second;
            else dp[i].second = -1;
        }
        upd(0,0,n-1,mp[i],dp[i].first);
        if(dp[i].first > mx){
            mx = dp[i].first;
            currIndx = i;
        }
    }
    vector<int> st;
    cout << mx << "\n";
    while(currIndx != -1){
        st.push_back(currIndx+1);
        currIndx = dp[currIndx].second;
    }
    while(st.size()>0){
        cout << st.back()<< " ";
        st.pop_back();

    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    solve();
    return 0;
}
