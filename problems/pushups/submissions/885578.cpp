#include <bits/stdc++.h>
using namespace std;
vector<long long> num(1000006,0);
long long prefmax[1000006];
void sumFactor()
{
    for(long long i = 1; i <= 1e6; i++)
    {
        for(long long j = i; j <= 1e6; j+=i)
        {
            num[j] += i;
        }
    }
}
void genSum()
{
    sumFactor();
    prefmax[0] = 0;
    for(int i =1; i <= 1e6; i++)
    {
        prefmax[i] = max(prefmax[i-1], num[i]);
    }
}
int main() {
	// your code goes here
	genSum();
    int t;
    cin>>t;
    while(t--)
    {
        int n;
        cin>>n;
        cout<<prefmax[n]<<endl;
    }
}
