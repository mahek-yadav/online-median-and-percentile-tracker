#include <algorithm>
#include <vector>
using namespace std;

#include <vector>
using namespace std;

class MedianTracker {
private:
    vector<long long> lowerHeap;
    vector<long long> upperHeap;
    vector<long long> allValues;

    void insertMaxHeap(long long value);
    long long removeMaxHeap();
    void insertMinHeap(long long value);
    long long removeMinHeap();

public:
    void insert(long long value);
    bool getMedian(double &answer) const;
    int getSize() const;
    const vector<long long>& getValues() const;
};


void MedianTracker::insertMaxHeap(long long value) {
    lowerHeap.push_back(value);
    int i = (int)lowerHeap.size() - 1;
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (lowerHeap[parent] >= lowerHeap[i]) break;
        swap(lowerHeap[parent], lowerHeap[i]);
        i = parent;
    }
}

long long MedianTracker::removeMaxHeap() {
    long long answer = lowerHeap[0];
    lowerHeap[0] = lowerHeap.back();
    lowerHeap.pop_back();

    int i = 0;
    while (true) {
        int left = 2 * i + 1, right = 2 * i + 2, largest = i;
        if (left < (int)lowerHeap.size() &&
            lowerHeap[left] > lowerHeap[largest]) largest = left;
        if (right < (int)lowerHeap.size() &&
            lowerHeap[right] > lowerHeap[largest]) largest = right;
        if (largest == i) break;
        swap(lowerHeap[i], lowerHeap[largest]);
        i = largest;
    }
    return answer;
}

void MedianTracker::insertMinHeap(long long value) {
    upperHeap.push_back(value);
    int i = (int)upperHeap.size() - 1;
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (upperHeap[parent] <= upperHeap[i]) break;
        swap(upperHeap[parent], upperHeap[i]);
        i = parent;
    }
}

long long MedianTracker::removeMinHeap() {
    long long answer = upperHeap[0];
    upperHeap[0] = upperHeap.back();
    upperHeap.pop_back();

    int i = 0;
    while (true) {
        int left = 2 * i + 1, right = 2 * i + 2, smallest = i;
        if (left < (int)upperHeap.size() &&
            upperHeap[left] < upperHeap[smallest]) smallest = left;
        if (right < (int)upperHeap.size() &&
            upperHeap[right] < upperHeap[smallest]) smallest = right;
        if (smallest == i) break;
        swap(upperHeap[i], upperHeap[smallest]);
        i = smallest;
    }
    return answer;
}

void MedianTracker::insert(long long value) {
    if (lowerHeap.empty() || value <= lowerHeap[0])
        insertMaxHeap(value);
    else
        insertMinHeap(value);

    if (lowerHeap.size() > upperHeap.size() + 1)
        insertMinHeap(removeMaxHeap());
    else if (upperHeap.size() > lowerHeap.size())
        insertMaxHeap(removeMinHeap());

    allValues.push_back(value);
}

bool MedianTracker::getMedian(double &answer) const {
    if (allValues.empty()) return false;

    if (lowerHeap.size() == upperHeap.size())
        answer = ((long double)lowerHeap[0] + (long double)upperHeap[0]) / 2.0;
    else
        answer = (double)lowerHeap[0];

    return true;
}

int MedianTracker::getSize() const {
    return (int)allValues.size();
}

const vector<long long>& MedianTracker::getValues() const {
    return allValues;
}
