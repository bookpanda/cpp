#include <cstddef>
#include <iostream>
#include <memory>
#include <utility>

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
        size_t current_size = get_size();
        if (current_size + 1 >= capacity_) {
            reserve(capacity_ * 3);
        }
        // data_[current_size] = element;
        std::construct_at(data_ + size_, std::move(element));
        size_ = current_size + 1;
    }
    const Element &at(std::size_t index) const { // Implement.
        if (index >= get_size())
            throw std::out_of_range("Index out of bounds");

        return data_[index];
    }
    std::size_t get_size() const {
        // Implement.
        return size_;
    }
    std::size_t get_capacity() const {
        // Implement
        return capacity_;
    }
    void shrink_to_fit() {
        // Implement
        if (capacity_ == size_)
            return;

        reserve(size_);
    }
    void pop_back() {
        // Implement
        if (size_ == 0)
            throw std::out_of_range("Vector is empty");

        --size_;
        std::destroy_at(data_ + size_);
    }

  private:
    // Data
    size_t size_{};
    size_t capacity_{1};
    Element *data_{};

    void reserve(size_t new_capacity) {
        size_t current_size = get_size();
        if (new_capacity < current_size)
            return;

        Element *new_data = allocate_helper(new_capacity);
        for (auto i{0uz}; i < current_size; i++) {
            // new_data[i] = data_[i];
            std::construct_at(new_data + i, std::move_if_noexcept(data_[i]));
        }
        for (size_t i = 0; i < size_; ++i) {
            std::destroy_at(data_ + i);
        }

        deallocate_helper(data_);
        data_ = new_data;
        capacity_ = new_capacity;
    }
    Element *allocate_helper(size_t new_capacity) {
        // allocate raw memory
        return static_cast<Element *>(operator new(new_capacity * sizeof(Element)));
    }
    void deallocate_helper(Element *data) { operator delete(data); }
};
} // namespace getcracked