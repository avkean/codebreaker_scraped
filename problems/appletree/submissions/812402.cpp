#include <iostream>
#include <algorithm>
#include <vector>
#include <tuple>
using namespace std;
using ti3=tuple<int, int, int>;

const int MN=1e5+13;
int N, E;
vector<ti3> vec;
int dp[MN];

int main()
{
    cin>>N>>E;
    while (E--)
    {
        int U, V, W; cin>>U>>V>>W; U++; V++;
        vec.push_back({U, V, W});
    }
    sort(vec.begin(), vec.end(), [](ti3 x, ti3 y) { return get<2>(x)<get<2>(y); });
    int z=0;
    for (auto [u, v, w]:vec)
    {
        int dpu=dp[u], dpv=dp[v];
        dp[u]=max(dp[u], dpv+1);
        dp[v]=max(dp[v], dpu+1);
        z=max(z, max(dp[u], dp[v]));
    }
    cout<<z<<endl;
    return 0;
}