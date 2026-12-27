#include <iostream>
#include <iomanip>
#include <random>
#include <initializer_list>
using namespace std;

constexpr int N = 100, DAYS = 365, RUNS = 200;
struct Stats {
    int lost = 0, faults = 0, copies = 0;
};

// One file, one day. The initial backup is free.
void step(int& pending, bool fault, bool copy, Stats& s) {
    ++pending;
    if (fault) {
        ++s.faults;
        s.lost += pending;
        pending = 0;
    }
    if (copy) {
        ++s.copies;
        pending = 0;
    }
}

bool test() {
    int x = 0;
    Stats s;
    cout << "day pending lost faults copies\n";
    for (int d = 1; d <= 8; ++d) {
        step(x, d == 6 || d == 8, d % 7 == 0, s);
        cout << d << ' ' << x << ' ' << s.lost << ' '
             << s.faults << ' ' << s.copies << '\n';
    }
    return x == 0 && s.lost == 7 &&
           s.faults == 2 && s.copies == 1;
}

// Rate is per thousand. Reuse scenarios across intervals.
Stats experiment(int k, int rate) {
    mt19937 gen(4200 + rate);
    Stats sum;
    for (int r = 0; r < RUNS; ++r) {
        int x[N] = {};
        for (int d = 1; d <= DAYS; ++d) {
            for (int i = 0; i < N; ++i) {
                unsigned long u;
                do {
                    u = gen();
                } while (u >= 4294967000UL);
                bool fault = int(u % 1000) < rate;
                step(x[i], fault, d % k == 0, sum);
            }
        }
    }
    return sum;
}

int main() {
    if (!test()) {
        cerr << "Test failed\n";
        return 1;
    }
    cout << "p(%) days lost faults copies sessions\n";
    cout << fixed << setprecision(3);
    for (int rate : {1, 3, 5}) {
        for (int k : {1, 7, 30}) {
            Stats s = experiment(k, rate);
            cout << rate / 10.0 << ' ' << k << ' '
                 << double(s.lost) / RUNS << ' '
                 << double(s.faults) / RUNS << ' '
                 << double(s.copies) / RUNS << ' '
                 << DAYS / k << '\n';
        }
    }
    return 0;
}
