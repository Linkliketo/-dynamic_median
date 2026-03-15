#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <chrono>
#include <unordered_map>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <sstream>
using namespace std;

// ============================================
// Algorithm 1: Naive Sorting Method
// ============================================
class NaiveMedian {
private:
    vector<double> data;

public:
    void insert(double x) {
        data.push_back(x);
        // Sort after each insertion
        sort(data.begin(), data.end());
    }

    double getMedian() {
        int n = data.size();
        if (n == 0) return 0;
        if (n % 2 == 1) {
            return data[n / 2];
        } else {
            return (data[n / 2 - 1] + data[n / 2]) / 2.0;
        }
    }

    void clear() {
        data.clear();
    }
};

// ============================================
// Algorithm 2: Dual Heap Method (Optimized)
// ============================================
class DualHeapMedian {
private:
    // maxHeap: stores smaller half (max heap)
    priority_queue<double> maxHeap;
    // minHeap: stores larger half (min heap)
    priority_queue<double, vector<double>, greater<double>> minHeap;

    // Lazy deletion
    unordered_map<double, int> delayed;
    int maxHeapSize, minHeapSize;

    // Prune deleted elements (template to support both heap types)
    template<typename T>
    void prune(T& heap) {
        while (!heap.empty()) {
            double top = heap.top();
            if (delayed.find(top) != delayed.end() && delayed[top] > 0) {
                delayed[top]--;
                if (delayed[top] == 0) {
                    delayed.erase(top);
                }
                heap.pop();
            } else {
                break;
            }
        }
    }

    // Balance the two heaps
    void balance() {
        // Ensure maxHeap has at least as many elements as minHeap
        if (maxHeapSize > minHeapSize + 1) {
            double top = maxHeap.top();
            maxHeap.pop();
            maxHeapSize--;
            minHeap.push(top);
            minHeapSize++;
            prune(maxHeap);
        } else if (maxHeapSize < minHeapSize) {
            double top = minHeap.top();
            minHeap.pop();
            minHeapSize--;
            maxHeap.push(top);
            maxHeapSize++;
            prune(minHeap);
        }
    }

public:
    DualHeapMedian() : maxHeapSize(0), minHeapSize(0) {}

    void insert(double x) {
        // Insert new element into maxHeap (stores smaller half)
        maxHeap.push(x);
        maxHeapSize++;

        // Move maxHeap top to minHeap (ensure all maxHeap elements <= minHeap elements)
        if (!maxHeap.empty() && !minHeap.empty()) {
            if (maxHeap.top() > minHeap.top()) {
                double maxTop = maxHeap.top();
                maxHeap.pop();
                maxHeapSize--;

                double minTop = minHeap.top();
                minHeap.pop();
                minHeapSize--;

                maxHeap.push(minTop);
                minHeap.push(maxTop);
                maxHeapSize++;
                minHeapSize++;
            }
        }

        // Balance the heaps
        balance();
    }

    // Remove element (lazy deletion)
    void remove(double x) {
        delayed[x]++;
        if (x <= maxHeap.top()) {
            maxHeapSize--;
            if (x == maxHeap.top()) {
                prune(maxHeap);
            }
        } else {
            minHeapSize--;
            if (x == minHeap.top()) {
                prune(minHeap);
            }
        }
        balance();
    }

    double getMedian() {
        // Ensure maxHeap has at least as many elements as minHeap
        if (maxHeapSize > minHeapSize) {
            return maxHeap.top();
        } else {
            return (maxHeap.top() + minHeap.top()) / 2.0;
        }
    }

    void clear() {
        while (!maxHeap.empty()) maxHeap.pop();
        while (!minHeap.empty()) minHeap.pop();
        delayed.clear();
        maxHeapSize = 0;
        minHeapSize = 0;
    }
};

// ============================================
// Algorithm 3: Sliding Window Median
// ============================================
class SlidingWindowMedian {
private:
    DualHeapMedian medianHelper;

public:
    vector<double> slidingMedian(vector<double>& nums, int w) {
        vector<double> result;
        int n = nums.size();

        // Initialize first window
        for (int i = 0; i < w; i++) {
            medianHelper.insert(nums[i]);
        }
        result.push_back(medianHelper.getMedian());

        // Slide the window
        for (int i = w; i < n; i++) {
            // Remove element leaving the window
            medianHelper.remove(nums[i - w]);
            // Add new element entering the window
            medianHelper.insert(nums[i]);
            // Get median
            result.push_back(medianHelper.getMedian());
        }

        medianHelper.clear();
        return result;
    }
};

// ============================================
// Test and Demo
// ============================================
void testBasic() {
    cout << "========== Basic Function Test ==========" << endl;

    vector<double> testData = {3, 1, 9, 25, 12};

    cout << "\n--- Naive Sorting Method ---" << endl;
    NaiveMedian naive;
    for (double x : testData) {
        naive.insert(x);
        cout << "Insert " << x << ", median = " << naive.getMedian() << endl;
    }

    cout << "\n--- Dual Heap Method ---" << endl;
    DualHeapMedian dual;
    for (double x : testData) {
        dual.insert(x);
        cout << "Insert " << x << ", median = " << dual.getMedian() << endl;
    }
}

void testPerformance() {
    cout << "\n========== Performance Test (100k Random Data) ==========" << endl;

    const int N = 100000;
    vector<double> testData(N);

    // Generate random data
    srand(time(0));
    for (int i = 0; i < N; i++) {
        testData[i] = rand() % 100000;
    }

    // Test naive sorting (only 1000, too slow otherwise)
    cout << "\n--- Naive Sorting (first 1000 only) ---" << endl;
    NaiveMedian naive;
    auto start = chrono::high_resolution_clock::now();
    for (int i = 0; i < 1000; i++) {
        naive.insert(testData[i]);
        naive.getMedian();
    }
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> naiveTime = end - start;
    cout << "Naive sort time: " << naiveTime.count() << " s" << endl;

    // Test dual heap method
    cout << "\n--- Dual Heap (100k data) ---" << endl;
    DualHeapMedian dual;
    start = chrono::high_resolution_clock::now();
    for (int i = 0; i < N; i++) {
        dual.insert(testData[i]);
        dual.getMedian();
    }
    end = chrono::high_resolution_clock::now();
    chrono::duration<double> dualTime = end - start;
    cout << "Dual heap time: " << dualTime.count() << " s" << endl;

    cout << "\n--- Performance Comparison ---" << endl;
    cout << "Naive (1000): " << naiveTime.count() << " s" << endl;
    cout << "Dual heap (100000): " << dualTime.count() << " s" << endl;
    cout << "Speedup: " << (naiveTime.count() * 100) / dualTime.count() << "x (approx)" << endl;
}

void testSlidingWindow() {
    cout << "\n========== Sliding Window Median Test ==========" << endl;

    vector<double> nums = {1, 3, -1, -3, 5, 3, 6, 7};
    int w = 3;

    cout << "Array: ";
    for (double x : nums) cout << x << " ";
    cout << "\nWindow size: " << w << endl;

    SlidingWindowMedian swm;
    vector<double> result = swm.slidingMedian(nums, w);

    cout << "Sliding window medians: ";
    for (double x : result) cout << x << " ";
    cout << endl;

    // Verification
    cout << "\nVerification:" << endl;
    for (int i = 0; i <= nums.size() - w; i++) {
        vector<double> window(nums.begin() + i, nums.begin() + i + w);
        sort(window.begin(), window.end());
        double expected;
        if (w % 2 == 1) {
            expected = window[w / 2];
        } else {
            expected = (window[w / 2 - 1] + window[w / 2]) / 2.0;
        }
        cout << "Window [" << i << "-" << i + w - 1 << "]: ";
        for (double x : window) cout << x << " ";
        cout << " -> median " << expected << endl;
    }
}

void testSlidingWindowLarge() {
    cout << "\n========== Large Sliding Window Test ==========" << endl;

    const int N = 10000;
    const int w = 100;
    vector<double> testData(N);

    srand(time(0));
    for (int i = 0; i < N; i++) {
        testData[i] = rand() % 10000;
    }

    SlidingWindowMedian swm;
    auto start = chrono::high_resolution_clock::now();
    vector<double> result = swm.slidingMedian(testData, w);
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> elapsed = end - start;

    cout << "Data size: " << N << ", window size: " << w << endl;
    cout << "Result count: " << result.size() << endl;
    cout << "Time: " << elapsed.count() << " s" << endl;
}

// ============================================
// Interactive Mode
// ============================================
void interactiveMode() {
    DualHeapMedian median;
    vector<double> allData;

    // Clear input buffer first
    cin.ignore();
    cin.clear();

    cout << "========== Dynamic Median Calculator ==========" << endl;
    cout << "Enter numbers separated by spaces:" << endl;
    cout << "Input: ";

    string line;
    getline(cin, line);

    if (!line.empty()) {
        stringstream ss(line);
        double x;
        while (ss >> x) {
            median.insert(x);
            allData.push_back(x);
        }
        cout << "Current median: " << median.getMedian() << endl;
    }

    while (true) {
        cout << "\nOptions:" << endl;
        cout << "1. Add more numbers" << endl;
        cout << "2. Show current median" << endl;
        cout << "3. Show all data" << endl;
        cout << "4. Exit" << endl;
        cout << "Choice: ";

        int choice;
        cin >> choice;

        if (choice == 1) {
            cout << "Enter numbers to add (separated by spaces): " << endl;
            cout << "Input: ";
            cin.ignore();
            getline(cin, line);
            if (!line.empty()) {
                stringstream ss(line);
                double x;
                while (ss >> x) {
                    median.insert(x);
                    allData.push_back(x);
                }
                cout << "Current median: " << median.getMedian() << endl;
            }
        } else if (choice == 2) {
            cout << "Current median: " << median.getMedian() << endl;
        } else if (choice == 3) {
            cout << "All data: ";
            for (double x : allData) cout << x << " ";
            cout << endl;
            cout << "Total count: " << allData.size() << endl;
        } else if (choice == 4) {
            cout << "Goodbye!" << endl;
            break;
        } else {
            cout << "Invalid choice." << endl;
        }
    }
}

int main() {
    // Set output precision
    cout << fixed << setprecision(1);

    cout << "========== Dynamic Median Calculator ==========" << endl;
    cout << "1. Interactive Mode (enter your own data)" << endl;
    cout << "2. Run Demo Tests" << endl;
    cout << "Choice: ";

    int choice;
    cin >> choice;

    if (choice == 1) {
        interactiveMode();
    } else if (choice == 2) {
        // Basic function test
        testBasic();

        // Performance test
        testPerformance();

        // Sliding window test
        testSlidingWindow();
        testSlidingWindowLarge();
    } else {
        cout << "Invalid choice." << endl;
    }

    return 0;
}
