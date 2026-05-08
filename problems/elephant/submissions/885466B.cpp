#include <vector>
#include "elephant_receiver.h"
std::vector<int> decode(int N, long long K) {
    // ใช้ static variable เพื่อหลีกเลี่ยงการใช้ Global Variable
    static long long DP[25][25];
    static bool initialized = false;
    
    // สร้างตาราง Dynamic Programming แบบเดียวกับภาคส่ง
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
    int k = 0;

    // ถอดรหัส (Unranking) ค่า K กลับเป็น Restricted Growth String
    for (int i = 0; i < N; ++i) {
        int len = N - 1 - i;
        for (int v = 0; v <= k; ++v) {
            long long ways = (v < k) ? DP[len][k] : DP[len][k+1];
            // ถ้าค่า K มากกว่าหรือเท่ากับจำนวนวิธีในกิ่งนี้ ให้หักลบค่า K แล้วไปเช็คตัวถัดไป
            if (K >= ways) {
                K -= ways;
            } else {
                A[i] = v;
                if (v == k) k++; // หากเป็นการสร้างกลุ่มใหม่ให้เพิ่มค่า Max Group (k)
                break;
            }
        }
    }
    
    return A;
}