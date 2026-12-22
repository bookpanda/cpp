#include <cstddef>
#include <mutex>
#include <utility>

// Write your solution here
// C++26 using GCC 16.2
// Debug with std::cerr or std::clog.
// !!! IMPORTANT !!!
// 99% of headers are pre-compiled for you server-side.
// If your submission fails to compile due to a missing header, add it to your submission.

namespace getcracked {
struct ControlBlock {
    size_t count_{};
    mutable std::mutex mutex_;
};

template <typename T> class SharedPointer {
  public:
    SharedPointer() noexcept : SharedPointer(nullptr) {}
    explicit SharedPointer(T *pointer) {
        if (pointer) {
            initialize(pointer);
        }
    }

    SharedPointer(const SharedPointer &other) noexcept : pointer_(other.pointer_), ctrl_(other.ctrl_) {
        if (ctrl_) {
            std::scoped_lock lock{ctrl_->mutex_};
            ++ctrl_->count_;
        }
    }

    SharedPointer &operator=(const SharedPointer &other) noexcept {
        // assignment = must release current ownership before acquiring new one
        if (this == &other) {
            return *this;
        }

        // acquire-before-release principle
        // if old and new control block are the same + count is 1, must increment count before release
        // so that ctrl block is not deleted
        ControlBlock *newCtrl_ = other.ctrl_;
        // avoiding dependence on other's state after releasing old ownership
        T *newPointer_ = other.pointer_;

        if (newCtrl_) {
            std::scoped_lock lock{newCtrl_->mutex_};
            ++newCtrl_->count_;
        }

        // release current ownership
        release();

        pointer_ = newPointer_;
        ctrl_ = newCtrl_;

        return *this;
    }

    SharedPointer(SharedPointer &&other) noexcept { steal_from(std::move(other)); }

    SharedPointer &operator=(SharedPointer &&other) noexcept {
        if (&other == this)
            return *this;

        release();
        steal_from(std::move(other));
        return *this;
    }

    ~SharedPointer() { release(); }

    void reset(T *pointer) {
        release();
        if (pointer) {
            initialize(pointer);
        }
    }

    size_t get_count() const {
        if (!ctrl_)
            return 0;

        std::scoped_lock lock{ctrl_->mutex_};
        return ctrl_->count_;
    }

    T *operator->() const { return pointer_; }
    T &operator*() const { return *pointer_; }
    operator bool() const noexcept { return pointer_ != nullptr; }

  private:
    void release() noexcept {
        if (!ctrl_)
            return;

        ControlBlock *localCtrl = ctrl_;
        T *localPtr = pointer_;
        bool shouldDelete = false;
        {
            std::scoped_lock lock{localCtrl->mutex_};
            shouldDelete = (--localCtrl->count_ == 0);
        }

        if (shouldDelete) {
            delete localPtr;
            delete localCtrl;
        }

        pointer_ = nullptr;
        ctrl_ = nullptr;
    }
    void initialize(T *pointer) {
        pointer_ = pointer;
        ctrl_ = new ControlBlock{1, {}};
    }
    void steal_from(SharedPointer &&other) noexcept {
        pointer_ = std::exchange(other.pointer_, nullptr);
        ctrl_ = std::exchange(other.ctrl_, nullptr);
    }
    T *pointer_{nullptr};
    ControlBlock *ctrl_{nullptr};
};
} // namespace getcracked