#include <type_traits>

// Write your solution here
// C++26 using GCC 16.2
// Debug with std::cerr or std::clog.
// !!! IMPORTANT !!!
// 99% of headers are pre-compiled for you server-side.
// If your submission fails to compile due to a missing header, add it to your submission.

namespace getcracked {
template <typename T> constexpr decltype(auto) move(T &&t) noexcept {
    // Your code here.
    return static_cast<std::remove_reference<T>::type &&>(t);
    // std::remove_reference<int>::type    // int
    // std::remove_reference<int&>::type   // int
    // std::remove_reference<int&&>::type  // int
    // static_cast<...&&>(t), cast argument to an rvalue ref

    // - & = reference to an lvalue.
    // - && = reference to an rvalue.
    // - T&& in a template with deduced T = forwarding reference (can accept either an lvalue or an rvalue)
    //      - if lvalue input: deduce T = int&, collapsed type = int&
    //      - if rvalue input: deduce T = int, collapsed type = int&&
}
} // namespace getcracked