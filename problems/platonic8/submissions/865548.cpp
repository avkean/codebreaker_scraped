#include <iostream>
#include <vector>
#include <cassert>
using namespace std;

int query(int x);

const int MN=413, MM=13;
const int inf32=1e9;
int N, M;
int opt[MM][MN], req[MM][MN];
vector<int> b;

void init()
{
    for (int j=2; j<=N; j++)
    {
        req[1][j]=req[1][(j+1)/2]+1;
        opt[1][j]=j/2;
    }
    for (int i=2; i<=M; i++)
    {
        for (int j=i+1; j<=N; j++)
        {
            req[i][j]=inf32;
            for (int k=1; k<=j; k++)
            {
                //cerr<<"AT: "<<i<<' '<<j<<' '<<k<<endl;
                int mx=-inf32;
                for (int l=0; l<=i; l++)
                {
                    if (l<=k && i-l<=j-k)
                    {
                        mx=max(mx, req[l][k]+req[i-l][j-k]);
                        //cerr<<l<<": "<<req[l][k]<<' '<<req[i-l][j-k]<<endl;
                    }
                }
                //cerr<<mx<<endl;
                if (mx<req[i][j])
                {
                    req[i][j]=mx;
                    opt[i][j]=k;
                }
            }
            req[i][j]++;
            //cerr<<"FINAL: "<<i<<' '<<j<<": "<<req[i][j]<<' '<<opt[i][j]<<endl;
        }
    }
}
void pbs(int st, int te, int l, int r)
{
    //cerr<<st<<' '<<te<<' '<<l<<' '<<r<<endl;
    assert(te-st+1<=r-l+1);
    if (te-st+1==r-l+1)
    {
        for (int i=st; i<=te; i++)
        {
            b[i]=l+i-st;
            //cerr<<"DETERMINED "<<i<<": "<<l+i-st<<endl;
        }
        return;
    }
    assert(req[te-st+1][r-l+1]);
    int k=l-1+opt[te-st+1][r-l+1];
    int div=query(k-1);
    //cerr<<"QUERIED "<<mid<<": "<<div<<endl;
    if (st<=div) pbs(st, div, l, k);
    if (div<te) pbs(div+1, te, k+1, r);
}

vector<int> findA(int n, int m)
{
    N=n; M=m;
    if (M==1) return vector<int>(N, 1);
    init();
    b.resize(M+1);
    b[1]=1;
    pbs(2, M, 2, N);
    vector<int> ans(N);
    for (int i=1; i<=M; i++) ans[b[i]-1]++;
    for (int i=1; i<N; i++) ans[i]+=ans[i-1];
    return ans;
}