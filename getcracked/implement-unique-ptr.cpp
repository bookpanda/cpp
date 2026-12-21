#include <stdexcept>
#include <utility>

// Write your solution here
// C++26 using GCC 16.2
// Debug with std::cerr or std::clog.
// !!! IMPORTANT !!!
// 99% of headers are pre-compiled for you server-side.
// If your submission fails to compile due to a missing header, add it to your submission.

namespace getcracked {
template <typename T> struct custom_deleter {
    void operator()(T *pointer) const { delete pointer; }
};

template <typename T, typename custom_deleter = custom_deleter<T>> class unique_ptr {
  public:
    unique_ptr() : unique_ptr(nullptr) {}
    unique_ptr(T *pointer) : pointer_(pointer) {}

    unique_ptr(const unique_ptr &) { throw std::logic_error("Do not implement"); };
    unique_ptr &operator=(const unique_ptr &) { throw std::logic_error("Do not implement"); };

    unique_ptr(unique_ptr &&other) noexcept { steal_from(std::move(other)); }

    unique_ptr &operator=(unique_ptr &&other) noexcept {
        if (&other == this)
            return *this;

        steal_from(std::move(other));
        return *this;
    }

    ~unique_ptr() {
        custom_deleter deleter;
        deleter(pointer_);
    }

    T *release() {
        T *temporary = pointer_;
        pointer_ = nullptr;
        return temporary;
    }

    void reset(T *pointer) {
        custom_deleter deleter;
        deleter(pointer_);
        pointer_ = pointer;
    }

    bool is_owning() const { return pointer_ != nullptr; }

    T &operator*() const { return *pointer_; }
    T *operator->() const { return pointer_; }
    operator bool() const { return is_owning(); }

  private:
    void steal_from(unique_ptr &&other) { pointer_ = std::exchange(other.pointer_, nullptr); }
    T *pointer_{nullptr};
};
} // namespace getcracked