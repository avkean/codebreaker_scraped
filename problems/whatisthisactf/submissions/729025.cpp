#include "whatisthisactf.h"
#include <bits/stdc++.h>

void set_sprintf_fmt_string(char* INPUT) {
    memcpy(INPUT, "%p.%p.%p.%p.%p.%p", 24);
}

void magic(char* INPUT, char* OUTPUT) {
    std::string s(OUTPUT);
	for(int i=s.size()-1;i>=0;--i){
		if(s[i]=='.'){
			s=s.substr(i);
			break;
		}
	}
    if (s.rfind("0x", 0) == 0) s = s.substr(2);
    if (s.size() < 16) s = std::string(16 - s.size(), '0') + s;
    memset(INPUT, 0, 1024);
    for (int i = 0; i < 8; i++) {
        std::string byteStr = s.substr(2 * (7 - i), 2);
        INPUT[i] = static_cast<unsigned char>(strtol(byteStr.c_str(), nullptr, 16));
    }
}
