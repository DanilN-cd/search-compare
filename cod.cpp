
#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <algorithm>
#include <random>

using namespace std;


void generate_poisson_data(vector<int>& arr) {
    mt19937 gen(random_device{}());

    poisson_distribution<int> dis(1000);

    for (int& x : arr) {
        x = dis(gen);
    }

    sort(arr.begin(), arr.end());
}

void generate_random_data(vector<int>& arr) {
    mt19937 gen(random_device{}());
    uniform_int_distribution<int> dis(1, 1000000);

    for (int& x : arr) {
        x = dis(gen);
    }

    sort(arr.begin(), arr.end());
}

void generate_uniform_data(vector<int>& arr) {
    for (int i = 0; i < arr.size(); i++) {
        arr[i] = (i + 1) * 10;
    }
}



int binary_search_custom(const vector<int>& arr, int x) {
    int left = 0;
    int right = arr.size() - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (arr[mid] == x)
            return mid;

        if (arr[mid] < x)
            left = mid + 1;
        else
            right = mid - 1;
    }

    return -1;
}


int interpolation_search(const vector<int>& arr, int x) {
    int left = 0;
    int right = arr.size() - 1;

    while (left <= right &&
           x >= arr[left] && x <= arr[right]) {

        if (arr[left] == arr[right])
            return arr[left] == x ? left : -1;

        int pos = left + (long long)(x - arr[left]) *
            (right - left) / (arr[right] - arr[left]);

        if (arr[pos] == x)
            return pos;

        if (arr[pos] < x)
            left = pos + 1;
        else
            right = pos - 1;
    }

    return -1;
}

pair<double, double> test_search(const vector<int>& data,
                                  const vector<int>& queries) {
    volatile int result = 0;

    auto start_binary = chrono::high_resolution_clock::now();

    for (int x : queries) {
        result = binary_search_custom(data, x);
    }

    auto end_binary = chrono::high_resolution_clock::now();

    double time_binary =
        chrono::duration_cast<chrono::nanoseconds>(
            end_binary - start_binary
        ).count();

    auto start_interpolation = chrono::high_resolution_clock::now();

    for (int x : queries) {
        result = interpolation_search(data, x);
    }

    auto end_interpolation = chrono::high_resolution_clock::now();

    double time_interpolation =
        chrono::duration_cast<chrono::nanoseconds>(
            end_interpolation - start_interpolation
        ).count();

    return {time_binary, time_interpolation};
}


void add_to_file(const vector<double>& res, int n,
                 const string& distribution, ofstream& file) {
    file << distribution << ";" << n << ";";

    for (size_t k = 0; k < res.size(); k++) {
        file << res[k] << ";";
    }

    file << "\n";
}

int main() {
    const int TEST_RUNS = 100;
    const int QUERIES = 200;

    vector<int> sizes = {100, 1000, 10000, 50000, 100000};

    mt19937 gen(random_device{}());

    ofstream file("search_results1.csv");

    file << "distribution;size;binary_search;interpolation_search\n";

    for (int size : sizes) {


        double avg_binary = 0;
        double avg_interpolation = 0;

        for (int t = 0; t < TEST_RUNS; t++) {
            vector<int> data(size);
            generate_random_data(data);

            vector<int> queries(QUERIES);
            uniform_int_distribution<int> dis(0, size - 1);

            for (int& x : queries) {
                x = data[dis(gen)];
            }

            auto res = test_search(data, queries);

            avg_binary += res.first;
            avg_interpolation += res.second;
        }

        avg_binary /= (TEST_RUNS * QUERIES);
        avg_interpolation /= (TEST_RUNS * QUERIES);

        add_to_file(
            {avg_binary, avg_interpolation},
            size,
            "random",
            file
        );


        avg_binary = 0;
        avg_interpolation = 0;

        for (int t = 0; t < TEST_RUNS; t++) {
            vector<int> data(size);
            generate_uniform_data(data);

            vector<int> queries(QUERIES);
            uniform_int_distribution<int> dis(0, size - 1);

            for (int& x : queries) {
                x = data[dis(gen)];
            }

            auto res = test_search(data, queries);

            avg_binary += res.first;
            avg_interpolation += res.second;
        }

        avg_binary /= (TEST_RUNS * QUERIES);
        avg_interpolation /= (TEST_RUNS * QUERIES);

        add_to_file(
            {avg_binary, avg_interpolation},
            size,
            "uniform",
            file
        );

        avg_binary = 0;
        avg_interpolation = 0;

        for (int t = 0; t < TEST_RUNS; t++) {
            vector<int> data(size);
            generate_poisson_data(data);

            vector<int> queries(QUERIES);
            uniform_int_distribution<int> dis(0, size - 1);

            for (int& x : queries) {
                x = data[dis(gen)];
            }

            auto res = test_search(data, queries);

            avg_binary += res.first;
            avg_interpolation += res.second;
        }

        avg_binary /= (TEST_RUNS * QUERIES);
        avg_interpolation /= (TEST_RUNS * QUERIES);

        add_to_file(
            {avg_binary, avg_interpolation},
            size,
            "poisson",
            file
        );

    }

    file.close();


    return 0;
}
