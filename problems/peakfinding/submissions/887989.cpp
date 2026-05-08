#include <iostream>
#include <algorithm> 
using namespace std;
int main() {
    int n;
    cin >> n;
    int max_height = -1;
    for (int i = 0; i < n; i++) {
        int current_height;
        cin >> current_height;
        if (current_height > max_height) {
            max_height = current_height;
        }
    }
    cout << max_height << endl;

}