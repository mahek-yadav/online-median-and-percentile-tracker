#include <algorithm>
#include <vector>
using namespace std;

class SortingBaseline {
private:
    vector<long long> values;
public:
    void insert(long long value);
    bool getMedian(double &answer) const;
    bool getPercentile(int p, long long &answer) const;
};


void SortingBaseline::insert(long long value) {
    values.push_back(value);
    sort(values.begin(), values.end());
}

bool SortingBaseline::getMedian(double &answer) const {
    if (values.empty()) return false;
    int n = (int)values.size();

    if (n % 2 == 1)
        answer = (double)values[n / 2];
    else
        answer = ((long double)values[n / 2 - 1] +
                  (long double)values[n / 2]) / 2.0;
    return true;
}

bool SortingBaseline::getPercentile(int p, long long &answer) const {
    if (values.empty() || !isValidPercentile(p)) return false;
    int n = (int)values.size();
    int rank = (p * n + 99) / 100;
    answer = values[rank - 1];
    return true;
}
