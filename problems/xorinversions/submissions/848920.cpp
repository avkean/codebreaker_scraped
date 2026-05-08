#include <iostream>
#include <cassert>
#include <vector>
#include <algorithm>
using namespace std;
using ll=long long;

const int MN=6e5+13, MK=22;
int N, Q, k=0;
int A[MN];
ll c0[MK], c1[MK];

void dnc(int l, int r, int dep)
{
    assert((1<<dep)==r-l+1);
    if (l==r) return;
    dep--;
    int mid=(l+r)>>1;
    ll z0=0, z1=0;
    vector<int> vec;
    for (int i=l; i<=mid; i++) vec.push_back(A[i]);
    sort(vec.begin(), vec.end());
    for (int i=mid+1; i<=r; i++)
    {
        z0+=vec.end()-upper_bound(vec.begin(), vec.end(), A[i]);
        z1+=lower_bound(vec.begin(), vec.end(), A[i])-vec.begin();
    }
    c0[dep]+=z0; c1[dep]+=z1;
    dnc(l, mid, dep); dnc(mid+1, r, dep);
}

int main()
{
    cin>>N>>Q;
    while ((1<<k)<N) k++;
    for (int i=0; i<N; i++) cin>>A[i];
    dnc(0, N-1, k);
    int cur=0;
    while (Q--)
    {
        int X; cin>>X;
        cur^=X;
        ll z=0;
        for (int i=0; i<MK; i++)
        {
            if ((cur>>i)&1) z+=c1[i];
            else z+=c0[i];
        }
        cout<<z<<endl;
    }
    return 0;
}