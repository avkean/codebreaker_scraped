#include <iostream>
#include <unordered_map>
#include <string>
using namespace std;

int main() {
    unordered_map<string, long long> cars;
    int queries, increase;
    string command, car;

    cin >> queries;

    while (queries > 0) {
        cin >> command >> car;

        if (command == "1") {
            cin >> increase;
            cars[car] += increase;
        }
        else {
            cout << cars[car] << "\n";
        }

        queries--;
    }
}