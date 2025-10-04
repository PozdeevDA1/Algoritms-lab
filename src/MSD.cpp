#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Получение цифры числа по разряду (слева направо)
int getDigit(int num, int exp, int base) {
    return (num / exp) % base;
}

// MSD сортировка (рекурсивная)
void MSDRadixSort(vector<int>& arr, int left, int right, int exp, int base) {
    if (left >= right || exp == 0) return;

    vector<vector<int>> buckets(base);
    
    for (int i = left; i <= right; i++) {
        int digit = getDigit(arr[i], exp, base);
        buckets[digit].push_back(arr[i]);
    }

    int index = left;
    for (int i = 0; i < base; i++) {
        if (!buckets[i].empty()) {
            for (int num : buckets[i]) arr[index++] = num;
            // Рекурсивная сортировка внутри корзины
            if (buckets[i].size() > 1) {
                MSDRadixSort(arr, index - buckets[i].size(), index - 1, exp / base, base);
            }
        }
    }
}

void radixSortMSD(vector<int>& arr) {
    int maxVal = *max_element(arr.begin(), arr.end());
    int base = 10;
    int exp = 1;
    while (maxVal / exp >= base) exp *= base;
    MSDRadixSort(arr, 0, arr.size() - 1, exp, base);
}

int main() {
    vector<int> arr = {329, 457, 657, 839, 436, 720, 355};
    cout << "Исходный массив: ";
    for (int num : arr) cout << num << " ";
    cout << endl;

    radixSortMSD(arr);

    cout << "Отсортированный массив: ";
    for (int num : arr) cout << num << " ";
    cout << endl;

    return 0;
}
