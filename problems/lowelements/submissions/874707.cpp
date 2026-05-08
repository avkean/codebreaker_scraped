#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(0);cin.tie(0);

    int num; // number of numbers in the Permutation array
    cin >> num;

    vector<int> permutation(num); // use vector to store number values

    cin >> permutation[0];
    int smallest = permutation[0];
    int count = 1;

    for (int i = 1; i < num; i++) // while looping through all values, store them and check if they are the smallest or not
    {
        cin >> permutation[i];

        if (permutation[i] <= smallest){
            smallest = permutation[i];
            count++;
        }
    }

    cout << count;

    return 0;
}