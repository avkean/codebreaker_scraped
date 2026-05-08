#include <iostream>
#include <vector>
#include <algorithm>
#include "rotate.h"
#define fi first
#define se second
using namespace std;
using pii=pair<int, int>;

void energy(int N, vector<int> A)
{
    vector<pii> vec;
    for (int i=0; i<N; i++) vec.push_back({A[i], i});
    sort(vec.begin(), vec.end());
    for (int i=(N+1)/2; i<N; i++)
    {
        int j=i-(N+1)/2;
        rotate({vec[i].se}, vec[j].fi+25000-vec[i].fi);
    }
}