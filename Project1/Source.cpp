#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>
#include <cstdint>
using namespace std;

using ll = long long;

void print_vec(const vector<int>& v) {
    for (size_t i = 0; i < v.size(); ++i) {
        if (i) cout << ' ';
        cout << v[i];
    }
    cout << '\n';
}

void bubbleSort(const vector<int>& arr, ll& comparisons, ll& swaps, double& ms) {
    vector<int> a = arr;
    comparisons = 0;
    swaps = 0;
    auto t0 = chrono::high_resolution_clock::now();
    int n = (int)a.size();
    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; ++j) {
            ++comparisons;
            if (a[j] > a[j + 1]) {
                swap(a[j], a[j + 1]);
                ++swaps;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
    auto t1 = chrono::high_resolution_clock::now();
    ms = chrono::duration<double, milli>(t1 - t0).count();
}

void insertionSort(const vector<int>& arr, ll& comparisons, ll& moves, double& ms) {
    vector<int> a = arr;
    comparisons = 0;
    moves = 0;
    auto t0 = chrono::high_resolution_clock::now();
    int n = (int)a.size();
    for (int i = 1; i < n; ++i) {
        int key = a[i];
        int j = i - 1;
        while (j >= 0) {
            ++comparisons;
            if (a[j] > key) {
                a[j + 1] = a[j];
                ++moves;
                --j;
            }
            else {
                break;
            }
        }
        a[j + 1] = key;
        ++moves;
    }
    auto t1 = chrono::high_resolution_clock::now();
    ms = chrono::duration<double, milli>(t1 - t0).count();
}

void selectionSort(const vector<int>& arr, ll& comparisons, ll& swaps, double& ms) {
    vector<int> a = arr;
    comparisons = 0;
    swaps = 0;
    auto t0 = chrono::high_resolution_clock::now();
    int n = (int)a.size();
    for (int i = 0; i < n - 1; ++i) {
        int minidx = i;
        for (int j = i + 1; j < n; ++j) {
            ++comparisons;
            if (a[j] < a[minidx]) minidx = j;
        }
        if (minidx != i) {
            swap(a[i], a[minidx]);
            ++swaps;
        }
    }
    auto t1 = chrono::high_resolution_clock::now();
    ms = chrono::duration<double, milli>(t1 - t0).count();
}

vector<int> make_random_vector(int n, unsigned seed) {
    vector<int> v(n);
    mt19937 rng(seed);
    uniform_int_distribution<int> dist(0, 1000000);
    for (int i = 0; i < n; ++i) v[i] = dist(rng);
    return v;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> sizes = { 10, 100, 1000 };
    unsigned base_seed = 123456u;

    for (int size : sizes) {
        cout << "=== Размер массива: " << size << " ===\n";
        auto base = make_random_vector(size, base_seed + (unsigned)size);

        if (size == 10) {
            cout << "Исходный массив:\n";
            print_vec(base);
        }

        ll comps = 0, swaps = 0, moves = 0;
        double ms = 0.0;

        bubbleSort(base, comps, swaps, ms);
        cout << "Пузырёк: сравнения=" << comps << ", свопы=" << swaps << ", время(ms)=" << ms << '\n';

        insertionSort(base, comps, moves, ms);
        cout << "Вставками: сравнения=" << comps << ", перемещения=" << moves << ", время(ms)=" << ms << '\n';

        selectionSort(base, comps, swaps, ms);
        cout << "Выбором: сравнения=" << comps << ", свопы=" << swaps << ", время(ms)=" << ms << '\n';

        if (size == 10) {
            auto sorted = base;
            sort(sorted.begin(), sorted.end());
            cout << "Отсортированный (проверка):\n";
            print_vec(sorted);
        }

        cout << '\n';
    }

    return 0;
}
