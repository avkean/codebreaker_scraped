#include "woodcutter.h"
#include <bits/stdc++.h>
#define int long long 
using namespace std;
set<int> h1;
set<int> v1;
multiset<int> h2;
multiset<int> v2;
void init(int32_t W, int32_t H){
    h1.insert(0);
    h1.insert(W);
    h2.insert(W);
    v1.insert(0);
    v1.insert(H);
    v2.insert(H);
}
long long horizontal_cut(int32_t X){
    auto it = v1.lower_bound(X);
    int e = *it;
    int s = *(--it);
    v2.erase(v2.find(e - s));
    v2.insert(e - X);
    v2.insert(X - s);
    v1.insert(X);
    return (*h2.rbegin()) * (*v2.rbegin());
}
long long vertical_cut(int32_t Y){
    auto it = h1.lower_bound(Y);
    int e = *it;
    int s = *(--it);
    h2.erase(h2.find(e - s));
    h2.insert(e - Y);
    h2.insert(Y - s);
    h1.insert(Y);
    return (*h2.rbegin()) * (*v2.rbegin());

}
