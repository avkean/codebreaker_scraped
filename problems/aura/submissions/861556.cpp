#include <iostream>
#include <cstring>
#include <algorithm>
#include <string.h>
#include <stdio.h>
#include <cmath>
#include <cctype>
#include <vector>
#include <utility>
#include <string_view>
#include <array>
#include <functional>
using namespace std;
int main(){
    int n;
    long long m;
    long long c;
    cin >> n >> m >> c;
    vector <long long> k(n);
    long long catcoins = m;
    for (int i = 0; i < n; i++)
    {
        cin >> k[i];
    }
    sort(k.begin(), k.end());
    for (int i = 0; i < n - 1; i++)
    {
        long long catcoins_added = c * (k[i + 1] - k[i]);
        if (catcoins_added >= m)
        {
            catcoins = catcoins + m;
        }
        else
        {
            catcoins = catcoins + catcoins_added;
        }
    }
    cout << catcoins;
}