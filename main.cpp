#include <iostream>
#include <iomanip>
#include <chrono>
#include <windows.h>

using namespace std;
using namespace chrono;

long long sumEvenIterative(int n, long long &ops) {
    long long sum = 0;
    ops = 0;

    for (int i = 2; i <= n; i += 2) {
        sum += i;
        ops++;
    }
    return sum;
}

long long sumEvenRecursive(int n, long long &ops) {
    ops++;
    if (n <= 0)
        return 0;

    if (n % 2 == 0)
        return n + sumEvenRecursive(n - 2, ops);
    else
        return sumEvenRecursive(n - 1, ops);
}

int main() {
    SetConsoleOutputCP(CP_UTF8);

    int testN[] = {10, 50, 100, 500, 1000, 5000, 10000};
    int totalTest = sizeof(testN) / sizeof(testN[0]);

    cout << "============================================================\n";
    cout << " ANALISIS PERBANDINGAN ITERATIF vs REKURSIF\n";
    cout << " Studi Kasus: Penjumlahan Bilangan Genap\n";
    cout << "============================================================\n\n";

    cout << left
         << setw(8)  << "n"
         << setw(12) << "Iteratif"
         << setw(12) << "Rekursif"
         << setw(15) << "Time I (ms)"
         << setw(15) << "Time R (ms)"
         << setw(10) << "Ops I"
         << setw(10) << "Ops R"
         << endl;

    cout << string(82, '-') << endl;

    for (int i = 0; i < totalTest; i++) {
        int n = testN[i];

        long long opsI = 0, opsR = 0;

        // ITERATIF
        auto startI = high_resolution_clock::now();
        long long resI = sumEvenIterative(n, opsI);
        auto endI = high_resolution_clock::now();
        double timeI = duration<double, milli>(endI - startI).count();

        // REKURSIF
        auto startR = high_resolution_clock::now();
        long long resR = sumEvenRecursive(n, opsR);
        auto endR = high_resolution_clock::now();
        double timeR = duration<double, milli>(endR - startR).count();

        cout << left
             << setw(8)  << n
             << setw(12) << resI
             << setw(12) << resR
             << setw(15) << fixed << setprecision(6) << timeI
             << setw(15) << fixed << setprecision(6) << timeR
             << setw(10) << opsI
             << setw(10) << opsR
             << endl;
    }

    cout << "\nKESIMPULAN:\n";
    cout << "- Kedua algoritma memiliki kompleksitas waktu Theta(n).\n";
    cout << "- Algoritma iteratif lebih efisien secara praktis.\n";
    cout << "- Algoritma rekursif memiliki overhead pemanggilan fungsi dan stack.\n";
    cout << "- Untuk nilai n besar, pendekatan iteratif lebih direkomendasikan.\n";

    return 0;
}
