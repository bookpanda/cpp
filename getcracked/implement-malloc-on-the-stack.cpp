#include <cstddef>
#include <new>

// Write your solution here
// C++26 using GCC 16.2
// Debug with std::cerr or std::clog.
// !!! IMPORTANT !!!
// 99% of headers are pre-compiled for you server-side.
// If your submission fails to compile due to a missing header, add it to your submission.

template <size_t Capacity> class StackAllocator {
  public:
    StackAllocator() : offset_(0) {}

    void *alloc(size_t size, size_t align = alignof(std::max_align_t)) {
        // TODO
        // std::cerr << "alloc size " << size << ", align " << align << "\n";

        // align the actual (base addr + offset_) (might not be aligned w/ align)
        uintptr_t addr = reinterpret_cast<uintptr_t>(memory_ + offset_);
        addr = (addr + align - 1) & ~(align - 1);
        size_t newOffset = addr - reinterpret_cast<uintptr_t>(memory_);
        if (newOffset + size > Capacity)
            return nullptr;

        // std::cerr << "- aligned size " << size << "\n";
        offset_ = newOffset + size;

        return reinterpret_cast<void *>(addr);
    }

    void reset() {
        // TODO
        offset_ = 0;
    }

    size_t remaining() const {
        // TODO
        return Capacity - offset_;
    }

  private:
    // TODO
    size_t offset_;
    char memory_[Capacity];
    // alignas(std::max_align_t) std::byte memory_[Capacity];
    // alignas(std::max_align_t) std::array<std::byte, Capacity> memory_{};
};