#include <bits/stdc++.h>
using namespace std;
vector<int> coin_flips(vector<int>b, int c)
{
    int x=0;
    for(int i=0;i<64;i++)
    {
        x^=b[i]*i;
    }
    vector<int>flips(1);
    flips[0]=c^x;
    return flips;
}