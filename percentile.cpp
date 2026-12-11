#include <algorithm>

bool findPercentile(const vector<long long>& values, int p, long long &answer) {
    if (values.empty() || !isValidPercentile(p)) return false;

    vector<long long> sortedValues = values;
    sort(sortedValues.begin(), sortedValues.end());

    int n = (int)sortedValues.size();
    int rank = (p * n + 99) / 100;
    answer = sortedValues[rank - 1];
    return true;
}
