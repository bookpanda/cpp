#include <cstddef>
#include <iostream>

// Write your solution here
// C++26 using GCC 16.2
// Debug with std::cerr or std::clog.
// !!! IMPORTANT !!!
// 99% of headers are pre-compiled for you server-side.
// If your submission fails to compile due to a missing header, add it to your submission.

namespace getcracked {
template <typename Element> class vector {
  public:
    void push_back(Element element) {
        // Implement.
    }
    const Element &at(std::size_t index) const {// Implement.
                                                return data_} std::size_t get_size() const {
        // Implement.
        return size_;
    }
    std::size_t get_capacity() const {
        // Implement
        return capacity_;
    }
    void shrink_to_fit() {
        // Implement
    }
    void pop_back() {
        // Implement
    }

  private:
    // Data
    size_t size_{};
    size_t capacity_{};
    Element *data_{};
};
} // namespace getcracked