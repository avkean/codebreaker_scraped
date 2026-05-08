#include <bits/stdc++.h>
using namespace std;
#define ll int
int confuse(int l, int r);

void kangaroo(int N, int Q) {
    bool prev = false;
    for (ll rgt = 1; rgt <= N; ++rgt){
        ll noToStun = prev ? 2 : 1;
        ll toggle = confuse(rgt - noToStun+1, rgt);
        if (toggle == noToStun) prev = false;
        else prev = true;
    }
    if (prev){
        confuse(N, N);
    }
}
