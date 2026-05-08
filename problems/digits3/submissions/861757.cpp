#include "digits3.h"
#include <string>
#include <algorithm>
#include <bitset>
std::string send_number(int k, int v) {
    if(k == 9){
        if (v == 1e9){
            return "0";
        }
        std::string s = std::to_string(v);
        return s;
    }
    std::string s = std::bitset<40>(v).to_string();
    return s;
}

int receive_number(int k, std::string s) {
    if(k == 9){
        if(s == "0"){
            return 1000000000;
        }
        return std::stoi(s);
    }
    int v = std::stoi(s, nullptr, 2);
    return  v;
}

