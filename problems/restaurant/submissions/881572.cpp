#include <algorithm>
#include <vector>
#include <iostream>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    long long N, M, S;
    cin >> N >> M >> S;
    
    vector<long long> Mainprice(M), sideprice(S);
    for (int i = 0; i < M; i++) cin >> Mainprice[i];
    for (int i = 0; i < S; i++) cin >> sideprice[i];
    
    sort(Mainprice.begin(), Mainprice.end());
    sort(sideprice.begin(), sideprice.end());
    
    // Keep N cheapest of each, reverse side so biggest pairs with biggest
    sort(sideprice.begin(), sideprice.begin() + N, greater<long long>());
    
    long long maxcost = 0;
    for (int i = 0; i < N; i++) {
        long long setcost = Mainprice[i] + sideprice[i];
        if (setcost > maxcost) maxcost = setcost;
    }
    
    cout << maxcost;
    return 0;
}
