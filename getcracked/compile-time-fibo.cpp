#include <iostream>

// Write your solution here
// C++26 using GCC 16.2
// Debug with std::cerr or std::clog.
// !!! IMPORTANT !!!
// 99% of headers are pre-compiled for you server-side.
// If your submission fails to compile due to a missing header, add it to your submission.

// Declare your template and types,
// as specified by the question.
template <size_t N> struct Fibonacci;

template <> struct Fibonacci<0> {
    static constexpr unsigned int value = 0;
};

template <> struct Fibonacci<1> {
    static constexpr unsigned int value = 1;
};

template <size_t N> struct Fibonacci {
    static constexpr unsigned int value = Fibonacci<N - 1>::value + Fibonacci<N - 2>::value;
};

template <size_t N> static constexpr unsigned int fibo = Fibonacci<N>::value;

// int main() {
//     static_assert(fibo<8> == 21);
//     return 0;
// }