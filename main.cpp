#include <algorithm>
#include <chrono>
#include <iostream>
#include <random>
#include <string>
#include <vector>
using namespace std;

unsigned long long factorial(unsigned n) {
    return n < 2 ? 1 : n * factorial(n - 1);
}

unsigned triangular(unsigned n) {
    return n == 0 ? 0 : n + triangular(n - 1);
}

unsigned digitProduct(unsigned n) {
    return n < 10 ? n : n % 10 * digitProduct(n / 10);
}

// перебор с возвратом
void permutations(string& word, size_t i) {
    if (i == word.size()) {
        cout << ' ' << word;
        return;
    }
    for (size_t j = i; j < word.size(); ++j) {
        swap(word[i], word[j]);
        permutations(word, i + 1);
        swap(word[i], word[j]);
    }
}

template <class T>
void bubble(vector<T>& a) {
    for (size_t end = a.size(); end > 1; --end) {
        bool changed = false;
        for (size_t i = 1; i < end; ++i)
            if (a[i] < a[i - 1]) {
                swap(a[i], a[i - 1]);
                changed = true;
            }
        if (!changed)
            break;
    }
}

template <class T>
void insertion(vector<T>& a) {
    for (size_t i = 1; i < a.size(); ++i) {
        T value = a[i];
        size_t j = i;
        // сдвигаем большие элементы
        while (j > 0 && a[j - 1] > value) {
            a[j] = a[j - 1];
            --j;
        }
        a[j] = value;
    }
}

template <class T>
void selection(vector<T>& a) {
    for (size_t i = 0; i < a.size(); ++i) {
        size_t smallest = i;
        for (size_t j = i + 1; j < a.size(); ++j)
            if (a[j] < a[smallest])
                smallest = j;
        swap(a[i], a[smallest]);
    }
}

template <class T>
bool compare(const string& title, const vector<T>& input) {
    auto expected = input;
    sort(expected.begin(), expected.end());
    void (*algorithms[])(vector<T>&) = {bubble<T>, insertion<T>, selection<T>};
    cout << title;
    for (auto sortArray : algorithms) {
        // одинаковый набор для сравнения
        auto copy = input;
        auto start = chrono::steady_clock::now();
        sortArray(copy);
        auto elapsed = chrono::steady_clock::now() - start;
        if (copy != expected)
            return false;
        cout << ' ' << chrono::duration_cast<chrono::microseconds>(elapsed).count() << "us";
    }
    cout << '\n';
    return true;
}

int main() {
    cout << "Factorial 5: " << factorial(5) << '\n';
    cout << "Triangular 6: " << triangular(6) << '\n';
    cout << "Digits 234: " << digitProduct(234) << '\n';
    string word = "ABC";
    cout << "Permutations:";
    permutations(word, 0);
    cout << "\nData Bubble Insertion Selection\n";

    mt19937 random(7);
    vector<int> input(800);
    vector<double> fractions;
    vector<string> words;
    for (int& x : input) {
        x = static_cast<int>(random() % 1000);
        fractions.push_back(x / 13.0);
        words.push_back(to_string(1000 + x));
    }
    auto nearly = input;
    sort(nearly.begin(), nearly.end());
    auto reversed = nearly;
    reverse(reversed.begin(), reversed.end());
    swap(nearly[397], nearly[403]);
    if (!compare("Ints-random", input) || !compare("Ints-nearly", nearly) ||
        !compare("Ints-reverse", reversed) || !compare("Doubles", fractions) ||
        !compare("Strings", words))
        return 1;
}
