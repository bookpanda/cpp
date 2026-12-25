#include <bit>
#include <limits>
#include <vector>

// Write your solution here
// C++26 using GCC 16.2
// Debug with std::cerr or std::clog.
// !!! IMPORTANT !!!
// 99% of headers are pre-compiled for you server-side.
// If your submission fails to compile due to a missing header, add it to your submission.

struct Bucket {
    int Start, End, Count;
};

using Buckets = std::vector<Bucket>;

class Histogram {
  public:
    Histogram(size_t count, size_t size) : count_(count + 1), size_(size), buckets_(count_) {
        for (auto i{0uz}; i < count_; i++) {
            buckets_[i].Start = i * size_;
            buckets_[i].End = ((i + 1) * size_);
        }
        buckets_.back().End = std::numeric_limits<int>::max();
        shift_ = std::countr_zero(size_);
    }

    Buckets Build(const std::vector<int> &latencies) {
        // Implement

        for (auto lt : latencies) {
            if (lt < 0) {
                throw std::logic_error("Latency figure cannot be less than 0.");
            }
            // size_t bucketIdx = std::min(lt / size_, count_ - 1);
            size_t bucketIdx = std::min(static_cast<size_t>(lt) >> shift_, count_ - 1);
            ++buckets_[bucketIdx].Count;
        }
        return buckets_;
    }

  private:
    // Implement
    size_t count_{};
    size_t size_{};
    size_t shift_{};
    Buckets buckets_{};
};