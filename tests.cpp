#include <iostream>
#include <vector>
#include <cmath>
#include <climits>
using namespace std;

bool closeEnough(double a, double b) {
    return fabs(a - b) < 0.000001;
}

bool checkTest(const string& name, const vector<long long>& input,
               double expectedMedian, long long expectedP90,
               long long expectedP95) {
    MedianTracker tracker;
    SortingBaseline baseline;

    for (int i = 0; i < (int)input.size(); i++) {
        tracker.insert(input[i]);
        baseline.insert(input[i]);
    }

    double median;
    long long p90, p95;
    bool ok = tracker.getMedian(median) &&
              findPercentile(tracker.getValues(), 90, p90) &&
              findPercentile(tracker.getValues(), 95, p95) &&
              closeEnough(median, expectedMedian) &&
              p90 == expectedP90 && p95 == expectedP95;

    if (ok) cout << "[PASS] " << name << "\n";
    else cout << "[FAIL] " << name << "\n";
    return ok;
}

bool runTests() {
    cout << "Running tests...\n";
    int passed = 0;
    const int total = 8;

    if (checkTest("single value", {10}, 10, 10, 10)) passed++;
    if (checkTest("even number of values", {10, 20}, 15, 20, 20)) passed++;
    if (checkTest("increasing values", {10, 20, 30, 40, 50}, 30, 50, 50)) passed++;
    if (checkTest("decreasing values", {50, 40, 30, 20, 10}, 30, 50, 50)) passed++;
    if (checkTest("repeated values", {7, 7, 7, 7}, 7, 7, 7)) passed++;
    if (checkTest("negative values and zero", {-10, -5, 0, 5, 10}, 0, 10, 10)) passed++;
    if (checkTest("large 64-bit values", {LLONG_MIN, 0, LLONG_MAX}, 0, LLONG_MAX, LLONG_MAX)) passed++;

    vector<long long> sample = {10, 20, 30};
    long long answer;
    bool invalidOK = !isValidPercentile(0) && !isValidPercentile(101) &&
                     !findPercentile(sample, 0, answer) &&
                     !findPercentile(sample, 101, answer);
    if (invalidOK) {
        cout << "[PASS] invalid percentile input\n";
        passed++;
    } else {
        cout << "[FAIL] invalid percentile input\n";
    }

    cout << "Result: " << passed << " / " << total << " test groups passed.\n";
    return passed == total;
}
