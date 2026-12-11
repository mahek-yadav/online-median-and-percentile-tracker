#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <chrono>
#include <iomanip>
using namespace std;
using namespace chrono;

double sortedMedian(const vector<long long>& v) {
    int n = (int)v.size();
    if (n % 2 == 1) return (double)v[n / 2];
    return ((long double)v[n / 2 - 1] + (long double)v[n / 2]) / 2.0;
}

long long sortedPercentile(const vector<long long>& v, int p) {
    int rank = (p * (int)v.size() + 99) / 100;
    return v[rank - 1];
}

void runBenchmark(const string& fileName) {
    int sizes[5] = {100, 500, 1000, 2000, 5000};
    const int repetitions = 5;

    ofstream summary(fileName.c_str());
    ofstream raw("benchmark_raw_measurements.csv");
    if (!summary.is_open() || !raw.is_open()) {
        cout << "Could not create benchmark CSV file(s).\n";
        return;
    }

    summary << "n,repetitions,two_heap_update_ms_avg,"
            << "baseline_sort_each_insert_ms_avg,percentile_query_ms_avg,correctness\n";
    raw << "n,repetition,two_heap_update_ms,baseline_sort_each_insert_ms,"
         << "percentile_query_ms,correctness\n";

    srand(102102); 
    cout << fixed << setprecision(6);

    for (int s = 0; s < 5; s++) {
        int n = sizes[s];
        double heapTotal = 0, baselineTotal = 0, queryTotal = 0;
        bool correct = true;

        for (int r = 0; r < repetitions; r++) {
            vector<long long> data;
            for (int i = 0; i < n; i++)
                data.push_back(rand() % 1000001 - 500000);

            MedianTracker tracker;
            steady_clock::time_point start = steady_clock::now();
            for (int i = 0; i < n; i++) tracker.insert(data[i]);
            steady_clock::time_point finish = steady_clock::now();
            double heapMs = duration<double, milli>(finish - start).count();
            heapTotal += heapMs;

            SortingBaseline baseline;
            start = steady_clock::now();
            for (int i = 0; i < n; i++) baseline.insert(data[i]);
            finish = steady_clock::now();
            double baselineMs = duration<double, milli>(finish - start).count();
            baselineTotal += baselineMs;

            double median;
            long long p90, p95;
            start = steady_clock::now();
            bool ok = tracker.getMedian(median) &&
                      findPercentile(tracker.getValues(), 90, p90) &&
                      findPercentile(tracker.getValues(), 95, p95);
            finish = steady_clock::now();
            double queryMs = duration<double, milli>(finish - start).count();
            queryTotal += queryMs;

            vector<long long> expected = data;
            sort(expected.begin(), expected.end());

            bool thisRunCorrect = ok && median == sortedMedian(expected) &&
                p90 == sortedPercentile(expected, 90) &&
                p95 == sortedPercentile(expected, 95);
            if (!thisRunCorrect) correct = false;

            raw << n << "," << (r + 1) << "," << heapMs << ","
                << baselineMs << "," << queryMs << ","
                << (thisRunCorrect ? "PASS" : "FAIL") << "\n";
        }

        double h = heapTotal / repetitions;
        double b = baselineTotal / repetitions;
        double q = queryTotal / repetitions;
        summary << n << "," << repetitions << "," << h << "," << b << ","
                << q << "," << (correct ? "PASS" : "FAIL") << "\n";

        cout << "n=" << n << " | two heaps: " << h
             << " ms | sorting baseline: " << b
             << " ms | " << (correct ? "PASS" : "FAIL") << "\n";
    }

    summary.close();
    raw.close();
    cout << "Saved averages to " << fileName
         << " and individual runs to benchmark_raw_measurements.csv\n";
}
