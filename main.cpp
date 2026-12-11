#include "median_tracker.cpp"
#include "validation.cpp"
#include "percentile.cpp"
#include "baseline.cpp"
#include "tests.cpp"
#include "benchmark.cpp"

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main(int argc, char* argv[]) {
    if (argc > 1) {
        string option = argv[1];
        if (option == "--test") return runTests() ? 0 : 1;
        if (option == "--benchmark") {
            string fileName = (argc > 2) ? argv[2] : "benchmark_results.csv";
            runBenchmark(fileName);
            return 0;
        }
    }

    MedianTracker tracker;

    while (true) {
        cout << "\n===== ONLINE MEDIAN AND PERCENTILE TRACKER =====\n";
        cout << "1. Insert response time\n2. Show median\n";
        cout << "3. Find percentile\n4. Display sorted measurements\n5. Exit\n";
        cout << "Enter choice: ";

        int choice;
        if (!(cin >> choice)) {
            cout << "Invalid input. Exiting.\n";
            break;
        }

        if (choice == 1) {
            long long value;
            cout << "Enter response time: ";
            if (!(cin >> value)) {
                cout << "Please enter a valid integer.\n";
                break;
            }

            tracker.insert(value);

            double medianValue;
            tracker.getMedian(medianValue);
            cout << "Inserted successfully. Total values: "
                 << tracker.getSize() << "\n";
            cout << "Current median: " << medianValue << "\n";
        }
        else if (choice == 2) {
            double answer;
            if (tracker.getMedian(answer))
                cout << "Median: " << answer << "\n";
            else
                cout << "No measurements inserted yet.\n";
        }
        else if (choice == 3) {
            int p;
            cout << "Enter percentile (1 to 100, e.g. 90): ";
            cin >> p;

            if (!isValidPercentile(p)) {
                cout << "Enter a percentile from 1 to 100.\n";
            } else if (tracker.getSize() == 0) {
                cout << "Insert values first.\n";
            } else {
                long long answer;
                findPercentile(tracker.getValues(), p, answer);
                cout << "P" << p << " = " << answer << "\n";
            }
        }
        else if (choice == 4) {
            if (tracker.getSize() == 0) {
                cout << "No measurements available.\n";
            } else {
                vector<long long> values = tracker.getValues();
                sort(values.begin(), values.end());
                cout << "Sorted values: ";
                for (int i = 0; i < (int)values.size(); i++)
                    cout << values[i] << " ";
                cout << "\n";
            }
        }
        else if (choice == 5) {
            cout << "Program closed.\n";
            break;
        }
        else {
            cout << "Invalid menu choice.\n";
        }
    }
    return 0;
}
