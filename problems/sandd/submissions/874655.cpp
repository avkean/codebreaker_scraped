#include <iostream>
using namespace std;
#include "sandd.h"

int getPrice (int P){
    int l = 0, r = P+1;
    bool c = demand(0) > supply(0);
    if(demand(0) == supply(0)) return 0;
    while(l < r){
        // cerr << l << ' ' << r << '\n';
        int mid = (l+r)>>1;
        if(c != (demand(mid) > supply(mid))) r = mid;
        else l = mid+1;
    }
    return (l == P+1 ? -1 : l);
}
