#include <bits/stdc++.h>
using namespace std;
int n, q;
string s;
vector<char> t, d;

int simulate(int start) {
    int current = start;
    for (int i=0;i<q;++i) {
        if (s[current-1] == t[i]) {
            if (d[i]=='L') {
                current--;
            } else current++;
            if (current == 0 || current == n+1) return current;
        }
    }
    return current;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n>>q>>s;
    t.resize(q);
    d.resize(q);
    for(int i=0;i<q;++i) cin>>t[i]>>d[i];

    int low=1, high=n, mid;
    int right=0, left=n+1;

    // find right square that falls off left
    while (low <= high) {
        mid = low + (high-low)/2;
        if (simulate(mid)==0) {
            right=mid;
            low = mid+1;
        } else {
            high= mid-1;
        }
    }
    //  find left square that falls off right
    low=1; high=n;
    while (low <= high) {
        mid = low + (high-low)/2;
        if (simulate(mid)==n+1) {
            left=mid;
            high= mid-1;
        } else {
            low = mid+1;
        }
    }

    cout << left-right-1;
}
