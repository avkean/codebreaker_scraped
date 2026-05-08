#include <bits/stdc++.h>
#include "alice.h"
using namespace std;
using namespace chrono;

namespace toalice {

    std::chrono::_V2::system_clock::time_point start, stop;
    int bobs = 0;
    int alices = 0;
    int aliceanswer = 0;

}

using namespace toalice;

void initAlice(int N, std::vector<std::pair<int,int>> V, int R){

    aliceanswer = R;

    start = high_resolution_clock::now();

}
int alice(int M, std::pair<int,int> &guess){
    
    stop = high_resolution_clock::now();

    alices += 4;

    // check if alice has answered
    int duration = duration_cast<milliseconds>(stop - start).count();

    if (duration >= 400) {
        guess = {aliceanswer, bobs - 3};
    } else if (duration >= 300) {
        guess = {aliceanswer, bobs - 2};
    } else if (duration >= 200) {
        guess = {aliceanswer, bobs - 1};
    } else if (duration >= 100) {
        guess = {aliceanswer, bobs};
    }

    start = high_resolution_clock::now();

    // answer if self

    while (alices >= aliceanswer) {
        this_thread::sleep_for(std::chrono::milliseconds(100));
        alices--;
    }
    bobs += 4;

    start = high_resolution_clock::now();

    return 0;
}
