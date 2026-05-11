#include <bits/stdc++.h>
using namespace std;

int binarySearch(const vector<int> &arr, int l, int r, const int x) {
    bool endFlag = false;
    int mid = -1;
    while (!endFlag) {
        if (l <= r) {
            mid = (l + r) / 2;
            if (arr[mid] == x) {
                endFlag = true;
            } else if (arr[mid] < x) {
                l = mid;
            } else { // arr[mid] > x
                r = mid;
            }
        }
        if (l - r == -1 || r - l == -1) {
            cerr << "The number is not in the list" << '\n';
            return -1;
        }
    }
    return mid;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> arr;
    for (int i = 0; i < 10; ++i) {
        arr.push_back(i);
    }

    int x;
    constexpr int l = -1;
    constexpr int r = 10;

    cin >> x;
    cout << binarySearch(arr, l, r, x) << '\n';

    return 0;
}