#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    
    for (int i = 1; i <= T; i++) {
    	long double C, X;
    	double F;
    	cin >> C >> F >> X;
    	
    	long double rate = 2, time = 0, minTime = X / rate;
    	
    	while (true) {
    		double timeToFarm = C / rate;
            time += timeToFarm;
            rate += F;
            double timeWithFarm = time + X / rate;

            if (timeWithFarm < minTime) minTime = timeWithFarm;
            else break;
		}
		
		cout << "Case #" << i << ": " << fixed << setprecision(7) << minTime << endl;
	}
	
    return 0;
}