#include <iostream>
#include <string>
#include <utility>
#include <algorithm>
#include "Vector.hpp"

static_assert(Numeric<int>);
static_assert(Numeric<double>);
static_assert(!Numeric<bool>);
static_assert(!Numeric<char>);
static_assert(!Numeric<std::string>);

int main() {
    Vector<int> a;
    a.push_back(1);
    a.push_back(2);
    a.push_back(3);
    std::cout << "After push_back: size = " << a.size()
              << ", back = " << a.back() << '\n';

    // Копирование и изменение копии
    Vector<int> b = a;
    std::cout << "After copy: b = " << b[0] << ' ' << b[1] << ' ' << b[2] << '\n';

    b.pop_back();
    std::cout << "After pop_back: b.size = " << b.size()
              << ", b.back = " << b.back() << ", a.back = " << a.back()
              << ", b.capacity = " << b.capacity() << '\n';
    b.shrink_to_fit();
    std::cout << "After shrink_to_fit: b.size = " << b.size()
              << ", b.capacity = " << b.capacity() << '\n';
    b.push_back(4);

    // Перемещение
    Vector<int> c = std::move(a);
    std::cout << std::boolalpha << "After move: a.empty = " << a.empty()
              << ", c.size = " << c.size() << '\n';
    std::cout << "Element access: front = " << c.front()
              << ", [1] = " << c[1] << ", at(1) = " << c.at(1)
              << ", back = " << c.back() << '\n';

    // Присваивание и резервирование ёмкости
    b.reserve(16);
    c = b;
    c.clear();

    std::cout << "a size: " << a.size() << ", cap: " << a.capacity() << '\n';
    std::cout << "b size: " << b.size() << ", cap: " << b.capacity() << '\n';
    std::cout << "c size: " << c.size() << ", cap: " << c.capacity() << '\n';
    std::cout << "b back: " << b.back() << '\n';

    Vector<int> numbers;
    numbers.push_back(30);
    numbers.push_back(10);
    numbers.push_back(20);

    std::cout << "Iterator traversal:";
    for (auto it = numbers.begin(); it != numbers.end(); ++it) {
        std::cout << ' ' << *it;
    }
    std::cout << '\n';

    std::sort(numbers.begin(), numbers.end());
    std::cout << "After sort (for_each):";
    std::for_each(numbers.begin(), numbers.end(), [](int number) {
        std::cout << ' ' << number;
    });
    std::cout << '\n';

    const int target = 20;
    auto found = std::find(numbers.begin(), numbers.end(), target);
    if (found != numbers.end()) {
        std::cout << "Find: " << *found
                  << " at index " << (found - numbers.begin()) << '\n';
    } else {
        std::cout << "Find: " << target << " not found\n";
    }

    return 0;
}
