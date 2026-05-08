#include <iostream>
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
using namespace std;

const int MX=256;
int Q;
int dp[MX][MX];

int main()
{
	ios_base::sync_with_stdio(0); cin.tie(0);
    cin>>Q;
    while (Q--)
    {
        string S; int X; cin>>S>>X;
        if (S=="add")
        {
            int fi=X/256, se=X%256;
            for (int i=0; i<256; i++)
            {
                if ((i&fi)==fi)
                {
                    dp[i][se]++;
                }
            }
        }
        else if (S=="del")
        {
            int fi=X/256, se=X%256;
            for (int i=0; i<256; i++)
            {
                if ((i&fi)==fi)
                {
                    dp[i][se]--;
                }
            }
        }
        else
        {
            int fi=X/256, se=X%256, z=0;
            for (int i=0; i<256; i++)
            {
                if ((i&se)==i)
                {
                    z+=dp[fi][i];
                }
            }
            cout<<z<<endl;
        }
    }
    return 0;
}