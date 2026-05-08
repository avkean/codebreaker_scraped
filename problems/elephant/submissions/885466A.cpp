#include <vector>
#include "elephant_sender.h"

long long encode(int N) {
    // ใช้ static variable ภายในฟังก์ชันเพื่อหลีกเลี่ยงการใช้ Global Variable ตามกฎ
    static long long DP[25][25];
    static bool initialized = false;
    
    // สร้างตาราง Dynamic Programming สำหรับคำนวณจำนวนวิธีย่อย (Bell Numbers แบบแบ่งกลุ่ม)
    if (!initialized) {
        for(int k = 0; k <= 21; ++k) DP[0][k] = 1;
        for(int len = 1; len <= 21; ++len) {
            for(int k = 0; k <= 21; ++k) {
                DP[len][k] = (long long)k * DP[len-1][k] + DP[len-1][k+1];
            }
        }
        initialized = true;
    }

    std::vector<int> A(N, 0);
    std::vector<int> reps; // เก็บตัวแทนของแต่ละโขลง

    // ตรวจสอบว่าช้างแต่ละตัวอยู่โขลงใดและสร้าง Restricted Growth String
    for (int i = 0; i < N; ++i) {
        bool found = false;
        for (int j = 0; j < (int)reps.size(); ++j) {
            // เรียกใช้ฟังก์ชัน same_group เพื่อเช็คความสัมพันธ์
            if (same_group(reps[j], i)) {
                A[i] = j;
                found = true;
                break;
            }
        }
        if (!found) {
            A[i] = reps.size();
            reps.push_back(i);
        }
    }

    // เข้ารหัส (Ranking) ข้อมูลโขลงช้างให้ออกมาเป็นจำนวนเต็มไม่ติดลบ K
    long long K = 0;
    int k = 0;
    for (int i = 0; i < N; ++i) {
        int len = N - 1 - i;
        for (int v = 0; v < A[i]; ++v) {
            if (v < k) {
                K += DP[len][k];
            } else {
                K += DP[len][k+1];
            }
        }
        if (A[i] == k) {
            k++;
        }
    }
    
    return K;
}


