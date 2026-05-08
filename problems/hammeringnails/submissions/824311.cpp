#include <iostream>
#include <vector>
#include <numeric>

using namespace std;
void solve() {
    int n;
    cin>>n; 

    vector<long long> h(n);
    for (int i = 0; i < n; ++i) {
        cin >> h[i];
    }

    if (n == 0) {
        cout << 0 << endl;
        return;
    }

    long long total_actions = 0;
    long long neg_diff_sum = 0;

    for (int i = 1; i < n; ++i) {
        long long diff = h[i] - h[i - 1];
        total_actions += abs(diff); 
        
        if (diff < 0) {
            neg_diff_sum += abs(diff); 
        }
    }
    long long final_height = h[0] - neg_diff_sum;
    total_actions += abs(final_height);

    cout << total_actions << endl;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    solve();

}