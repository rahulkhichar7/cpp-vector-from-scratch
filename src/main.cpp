#include "myvector/vector.h"
#include <iostream>

int main() {
    MyVector<int> numbers;
    numbers.push_back(10);
    numbers.push_back(30);
    numbers.insert(1, 20);
    numbers.erase(0);

    for (int n : numbers) {
        std::cout << n << ' ';
    }
    std::cout << '\n';
}
