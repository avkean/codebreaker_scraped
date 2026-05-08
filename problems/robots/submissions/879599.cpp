#include "robots.h"
#include "bits/stdc++.h"
using namespace std;
#define inf LLONG_MAX/20
#define mp make_pair
#define pi pair<int, int>

/*
before, what i did was:
for every weak robot in ascending order
we delete the <mid> toys with the highest *weight*
what needs to be corrected is that:
- we have to find all the toys that the current robot can lift
- then we delete the <mid> toys the largest *size*
*/

int rwn, rsn, tn;
int rw[50007], rs[50007];
pi t[1000007];

bool check(int mid) {
    int track = 0;
    priority_queue<int> bruh;
    for (int i = 0; i < rwn; i++) {
        while (track < tn && t[track].first < rw[i]) {
            bruh.push(t[track].second);
            track++;
        }
        int matthew_reuben_chow = mid;
        while (matthew_reuben_chow && !bruh.empty()) {
            bruh.pop();
            matthew_reuben_chow--;
        }
    }
    priority_queue<int, vector<int>, greater<int>> ihateniggers6767;
    while (!bruh.empty()) {
        ihateniggers6767.push(bruh.top());
        bruh.pop();
    }
    while (track < tn) {
        ihateniggers6767.push(t[track].second);
        track++;
    }
    for (int i = 0; i < rsn; i++) {
        int ihatejews4141 = mid;
        while(!ihateniggers6767.empty() && ihatejews4141 && ihateniggers6767.top() < rs[i]) {
            ihateniggers6767.pop();
            ihatejews4141--;
        }
    }
    return ihateniggers6767.empty();
}

int putaway(int A, int B, int T, int X[], int Y[], int W[], int S[]) {
    rwn = A;
    rsn = B;
    tn = T;
    for (int i = 0; i < rwn; i++) {
        rw[i] = X[i];
    }
    sort(rw, rw + rwn);
    for (int i = 0; i < rsn; i++) {
        rs[i] = Y[i];
    }
    sort(rs, rs + rsn);
    for (int i = 0; i < tn; i++) {
        t[i] = mp(W[i], S[i]);
    }
    sort(t, t + tn);
    int l = 1, r = T;
    int ans = -1;
    while (l <= r) {
        int mid = (l + r) / 2;
        if (check(mid)) {
            ans = mid;
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }
    return ans;
}

