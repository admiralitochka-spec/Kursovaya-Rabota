#include <algorithm>
#include <cassert>
#include <iomanip>
#include <iostream>
#include <random>
#include <vector>
using namespace std;

struct Stats {
    int normal = 0, unwanted = 0, rejected = 0;
};
// Function prototypes
Stats process(const vector<int>& requests, int limit);
Stats simulateHour(int limit, int bad, mt19937& rng);
void experiment(int limit, int bad, mt19937& rng);
void test();

int main() {
    test();
    mt19937 rng(42);
    cout << fixed << setprecision(2);
    cout << "Limit Bad Normal Unwanted Rejected\n";
    for (int limit : {20, 40, 60})
        for (int bad : {0, 30, 60})
            experiment(limit, bad, rng);
    return 0;
}

// Function implementations
Stats process(const vector<int>& requests, int limit) {
    Stats s;
    for (size_t i = 0; i < requests.size(); ++i) {
        if (i < static_cast<size_t>(limit)) {
            if (requests[i] == 0) ++s.normal;
            else ++s.unwanted;
        } else if (requests[i] == 0) ++s.rejected;
    }
    return s;
}

Stats simulateHour(int limit, int bad, mt19937& rng) {
    Stats total;
    for (int minute = 0; minute < 60; ++minute) {
        vector<int> requests(30, 0);
        requests.insert(requests.end(), bad, 1);
        shuffle(requests.begin(), requests.end(), rng);
        Stats s = process(requests, limit);
        total.normal += s.normal;
        total.unwanted += s.unwanted;
        total.rejected += s.rejected;
    }
    return total;
}

void experiment(int limit, int bad, mt19937& rng) {
    Stats total;
    for (int i = 0; i < 1000; ++i) {
        Stats s = simulateHour(limit, bad, rng);
        assert(s.normal + s.rejected == 1800);
        assert(s.normal + s.unwanted ==
               60 * min(limit, 30 + bad));
        total.normal += s.normal;
        total.unwanted += s.unwanted;
        total.rejected += s.rejected;
    }
    cout << limit << ' ' << bad << ' '
         << total.normal / 1000.0 << ' '
         << total.unwanted / 1000.0 << ' '
         << total.rejected / 1000.0 << '\n';
}

void test() {
    vector<int> requests;
    for (int i = 0; i < 30; ++i) {
        requests.push_back(0);
        requests.push_back(1);
    }
    Stats s = process(requests, 20);
    assert(s.normal == 10 && s.unwanted == 10 &&
           s.rejected == 20);
    s = process(requests, 40);
    assert(s.normal == 20 && s.unwanted == 20 &&
           s.rejected == 10);
    s = process(requests, 60);
    assert(s.normal == 30 && s.unwanted == 30 &&
           s.rejected == 0);
}
