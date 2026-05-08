#include "squarerect.h"
#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <random>
using namespace std;
using pii=pair<int, int>;

const int MN=113;
int res[MN][MN];
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

int get1(int x, int y)
{
    int l, r;
    l=0; r=x;
    for (int i=20+x%20; i<x; i+=20) if (!res[i][y]) l=i;
    while (l+1<r)
    {
        int mid=(l+r)>>1;
        if (inside_shape(mid, y)) r=mid;
        else l=mid;
    }
    int mn=r;
    l=x; r=101;
    for (int i=80+x%20; i>x; i-=20) if (!res[i][y]) r=i;
    while (l+1<r)
    {
        int mid=(l+r)>>1;
        if (inside_shape(mid, y)) l=mid;
        else r=mid;
    }
    int mx=l;
    return mx-mn;
}
int get2(int x, int y)
{
    //cerr<<"GET2 "<<x<<' '<<y<<endl;
    int l, r;
    l=0; r=y;
    for (int i=20+y%20; i<y; i+=20) if (!res[x][i]) l=i;
    //cerr<<l<<" TO "<<r<<endl;
    while (l+1<r)
    {
        int mid=(l+r)>>1;
        if (inside_shape(x, mid)) r=mid;
        else l=mid;
    }
    int mn=r;
    l=y; r=101;
    for (int i=80+y%20; i>y; i-=20) if (!res[x][i]) r=i;
    //cerr<<l<<" TO "<<r<<endl; cerr<<res[r][y]<<endl;
    while (l+1<r)
    {
        int mid=(l+r)>>1;
        if (inside_shape(x, mid)) l=mid;
        else r=mid;
    }
    int mx=l;
    //cerr<<mn<<' '<<mx<<endl;
    return mx-mn;
}
bool get(int x, int y)
{
    int l, r;
    l=0; r=x;
    for (int i=20+x%20; i<x; i+=20) if (!res[i][y]) l=i;
    while (l+1<r)
    {
        int mid=(l+r)>>1;
        if (inside_shape(mid, y)) r=mid;
        else l=mid;
    }
    int mnx=r;
    l=x; r=101;
    for (int i=80+x%20; i>x; i-=20) if (!res[i][y]) r=i;
    while (l+1<r)
    {
        int mid=(l+r)>>1;
        if (inside_shape(mid, y)) l=mid;
        else r=mid;
    }
    int mxx=l;
    l=0; r=y;
    for (int i=20+y%20; i<y; i+=20) if (!res[x][i]) l=i;
    //cerr<<l<<" TO "<<r<<endl;
    while (l+1<r)
    {
        int mid=(l+r)>>1;
        if (inside_shape(x, mid)) r=mid;
        else l=mid;
    }
    int mny=r;
    //cerr<<mnx<<' '<<mny<<' '<<mxx<<' '<<mny+mxx-mnx<<endl;
    
    if (mny+mxx-mnx<=100 && inside_shape(mnx, mny+mxx-mnx))
    {
        return mny+mxx-mnx==100 || !inside_shape(mnx, mny+mxx-mnx+1);
    }
    else return 0;
}
bool am_i_square(int N, int Q)
{
    //cerr<<"HERE"<<endl;
    vector<pii> vec;
    for (int i=20; i<=80; i+=20)
    {
        for (int j=20; j<=80; j+=20)
        {
            vec.push_back({i, j});
            res[i][j]=-1;
        }
    }
    shuffle(vec.begin(), vec.end(), rng);
    for (auto [x, y]:vec)
    {
        if (inside_shape(x, y))
        {
            //cerr<<"FOUND "<<x<<' '<<y<<endl;
            return get(x, y);
        }
        else res[x][y]=0;
    }
    vec.clear();
    for (int i=1; i<=61; i+=20)
    {
        vec.push_back({i, 81});
        vec.push_back({81, i});
    }
    vec.push_back({81, 81});
    shuffle(vec.begin(), vec.end(), rng);
    for (auto [x, y]:vec)
    {
        //cerr<<x<<' '<<y<<endl;
        if (inside_shape(x, y))
        {
            if (x==81 && y==81) return 1;
            else if (x!=81) return get1(x, y)==19;
            else return get2(x, y)==19;
        }
        else res[x][y]=0;
    }
    return 0;
}