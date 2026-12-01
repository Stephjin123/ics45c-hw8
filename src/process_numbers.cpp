#include "process_numbers.hpp"

#include <algorithm>
#include <iostream>
#include <iterator>
#include <vector>

void split_odd_even(std::istream& numbers,
                    std::ostream& odds, std::ostream& evens) {
    std::vector<int> v{std::istream_iterator<int>{numbers},
                       std::istream_iterator<int>{}};
    std::ranges::sort(v);

    // n % 2 != 0, not n % 2 == 1: -3 % 2 is -1 in C++
    auto is_odd = [](int n) { return n % 2 != 0; };
    auto is_even = [](int n) { return n % 2 == 0; };

    std::ranges::copy_if(v, std::ostream_iterator<int>{odds, " "}, is_odd);
    odds << '\n';
    std::ranges::copy_if(v, std::ostream_iterator<int>{evens, "\n"}, is_even);
}
