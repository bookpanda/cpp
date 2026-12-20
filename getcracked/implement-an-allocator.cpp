#include <algorithm>
#include <cstddef>
#include <limits>
#include <memory>
#include <new>

// Write your solution here
// C++26 using GCC 16.2
// Debug with std::cerr or std::clog.
// !!! IMPORTANT !!!
// 99% of headers are pre-compiled for you server-side.
// If your submission fails to compile due to a missing header, add it to your submission.

// DO NOT CHANGE THIS STRUCT.
struct ChunkHeader {
    const static inline size_t HeaderMagicId = std::numeric_limits<size_t>::max();
    size_t Size{HeaderMagicId};
    size_t Magic{HeaderMagicId};
};

// DO NOT CHANGE THIS STRUCT.
struct Chunk {
    ChunkHeader Header;
    std::byte *Memory{nullptr};
};

class Allocator {
  public:
    explicit Allocator(size_t capacity) : capacity_{capacity}, chunks_{std::make_unique<std::byte[]>(capacity)} {}

    Allocator(size_t capacity, std::byte *allocated) : capacity_{capacity}, chunks_{allocated} {}

    // Delete the copy and move special member functions
    Allocator(const Allocator &) = delete;
    void operator=(const Allocator &) = delete;
    Allocator(Allocator &&) = delete;
    void operator=(const Allocator &&) = delete;

    std::byte *Allocate(size_t capacity, size_t align = sizeof(void *)) {
        // Implement
        align = std::max(align, sizeof(ChunkHeader));
        if (capacity <= align) {
            capacity = align;
        } else {
            const auto difference = (capacity % align != 0) ? align - (capacity % align) : 0;
            capacity += difference;
        }

        auto remaining = capacity_ - used_;
        if (remaining < capacity) {
            throw std::bad_alloc();
        }

        const auto requested = capacity + sizeof(ChunkHeader);
        if (remaining < requested) {
            throw std::bad_alloc();
        }

        auto *allocation = AllocateNextSlot(capacity);
        if (allocation) {
            used_ += requested;
        }
        return allocation;
    }

    void Deallocate(std::byte *bytes) {
        // Implement
        if (!bytes) {
            return;
        }
        ChunkHeader *header = reinterpret_cast<ChunkHeader *>(bytes - sizeof(ChunkHeader));
        if (header->Magic != ChunkHeader::HeaderMagicId) {
            throw std::bad_alloc();
        }
        used_ -= header->Size + sizeof(ChunkHeader);
        header->Size = header->Magic = 0;
    }

  private:
    std::byte *AllocateNextSlot(size_t capacity) {
        if (!chunks_) {
            return nullptr;
        }
        const auto location = used_;
        if (location == capacity_) {
            return nullptr;
        }
        const Chunk *chunk =
            new (chunks_.get() + location) Chunk{ChunkHeader{capacity}, chunks_.get() + location + sizeof(ChunkHeader)};

        return chunk->Memory;
    }

    size_t capacity_;
    size_t used_{0};
    std::unique_ptr<std::byte[]> chunks_{nullptr};
};