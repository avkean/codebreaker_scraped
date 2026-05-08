#include <bits/stdc++.h>
using namespace std;

int main() {
    long long x, y, z, V;
    cin >> x >> y >> z >> V;
    if (V == x * y * z){
        cout << 1;
        return 0;
    }
    long long ans = 0;
    long long positions = 0;
    // find all x, y, z triplets of the box
    for (long long i = 1; i <= cbrt(V); i++){
        if (V % i == 0){
            long long area = V / i;
            for (long long j = 1; j <= sqrt(area); j++){
                if (area % j == 0){
                    vector<long long> dimensions = {i, j, area/j};
                    sort(dimensions.begin(), dimensions.end());
                    do {
                        long long a = dimensions[0];
                        long long b = dimensions[1];
                        long long c = dimensions[2];
                    	if (a <= x and b <= y and c <= z){
                    	    positions = (x - a + 1) * (y - b + 1) * (z - c + 1);
                    	    ans = max(ans, positions);
                    	}
                    } while (next_permutation(dimensions.begin(), dimensions.end()));
                }
            }
        }
    }
    cout << ans;
    return 0;
}