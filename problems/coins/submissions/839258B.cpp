#include <bits/stdc++.h>
using namespace std;
int find_coin(vector<int>b)
{
    int x=0;
    for(int i=0;i<64;i++)
    {
        x^=b[i]*i;
    }
    return x;
}