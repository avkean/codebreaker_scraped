#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int n;
    cin>>n;

    deque<int> gaybriel;
    int ones=0,zeros=0;

    for (int i=0;i<n;i++) {
        int type,b;
        cin>>type;
        if (type==1) {
            cin>>b;
            gaybriel.push_back(b);
            if (b==1) {
                ones++;
                }
            else {
                zeros++;
            }
        }
        else if (type==2) {
            int val=gaybriel.back();
            gaybriel.pop_back();
            if (val==1) {
                ones--;
            }
            else {
                zeros--;
            }
        }
        else if (type==3) {
            cin>>b;
            gaybriel.push_front(b);
            if (b==1) {
                ones++;
            }
            else {
                zeros++;
            }
        }
        else if (type==4) {
            int val = gaybriel.front();
            gaybriel.pop_front();
            if (val==1) {
                ones--;
                }
            else {
                zeros--;
            }
        }

        else if (type==5) {
            if (zeros>0) {
                cout<<0<<'\n';
            } else {
                cout<<1<<'\n';
            }
        }
    }
}