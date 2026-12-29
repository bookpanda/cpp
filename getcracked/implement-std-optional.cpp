#include <iostream>
#include <type_traits>

// Write your solution here
// C++26 using GCC 16.2
// Debug with std::cerr or std::clog.
// !!! IMPORTANT !!!
// 99% of headers are pre-compiled for you server-side.
// If your submission fails to compile due to a missing header, add it to your submission.

namespace aux {
template <typename T> struct IsSmallType : std::true_type {};

template <typename T>
    requires(sizeof(T) > sizeof(void *) || alignof(T) > alignof(void *))
struct IsSmallType<T> : std::false_type {};

template <typename T, bool IsSmallType = IsSmallType<T>::value> class optional;

template <typename T> class optional<T, false> {
  public:
    void operator=(const optional &) = delete;
    void operator=(optional &&) = delete;
    optional(const optional &) = delete;
    optional(optional &&) = delete;

    optional() {
        // Implement
    }

    optional(T other) {
        // Implement, constructor takes by copy.
        data_ = new T{other};
    }

    ~optional() { delete data_; }

    [[nodiscard]] operator bool() const {
        // Implement
        return has_value();
    }
    [[nodiscard]] bool has_value() const {
        // Implement
        return data_ != nullptr;
    };
    [[nodiscard]] T &operator*() const {
        // Implement
        return value();
    }
    T &value() const {
        // Implement
        return *data_;
    }

  private:
    T *data_{nullptr};
};

template <typename T> class optional<T, true> {
  public:
    void operator=(const optional &) = delete;
    void operator=(optional &&) = delete;
    optional(const optional &) = delete;
    optional(optional &&) = delete;

    optional() {}

    optional(T other) : present_{true} { ::new (data_) T{other}; }

    ~optional() {
        if (!present_)
            return;

        std::launder(reinterpret_cast<const T *>(data_))->~T();
    }

    [[nodiscard]] operator bool() const {
        // Implement
        return has_value();
    }
    [[nodiscard]] bool has_value() const {
        // Implement
        return present_;
    };
    [[nodiscard]] const T &operator*() const {
        // Implement
        return value();
    }
    const T &value() const {
        // Implement
        return *std::launder(reinterpret_cast<const T *>(data_));
    }

  private:
    alignas(T) std::byte data_[sizeof(T)];
    bool present_{false};
};
} // namespace aux