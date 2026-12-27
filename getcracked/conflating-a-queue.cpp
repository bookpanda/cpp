#include <optional>
#include <queue>
#include <string>
#include <unordered_map>

// Write your solution here
// C++26 using GCC 16.2
// Debug with std::cerr or std::clog.
// !!! IMPORTANT !!!
// 99% of headers are pre-compiled for you server-side.
// If your submission fails to compile due to a missing header, add it to your submission.

struct Instrument {
    std::string Symbol;
    double Price;
};

template <typename T> class getcrackedQueue {
  public:
    void write(const T &item) {
        // Implement
        if (kv_.find(item.Symbol) == kv_.end()) {
            queue_.push(item.Symbol);
        }
        kv_[item.Symbol] = item.Price;
    }

    std::optional<T> read() {
        // Implement
        if (queue_.empty())
            return std::nullopt;

        auto key = queue_.front();
        queue_.pop();
        auto it = kv_.find(key);
        double value = it->second;
        kv_.erase(it);

        return T{key, value};
    }

    bool try_read(T &item) {
        // Implement
        // Returns true if item was set inside this method, false otherwise.
        auto out = read();
        if (out == std::nullopt)
            return false;
        item = out.value();
        return true;
    }

    [[nodiscard]] bool empty() const {
        // Implement
        return queue_.empty();
    }

    [[nodiscard]] std::size_t size() const {
        // Implement
        return queue_.size();
    }

  private:
    std::queue<std::string> queue_;
    std::unordered_map<std::string, double> kv_;
};