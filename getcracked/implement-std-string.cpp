#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstring>
#include <iterator>
#include <stdexcept>
#include <utility>

// Write your solution here
// C++26 using GCC 16.2
// Debug with std::cerr or std::clog.
// !!! IMPORTANT !!!
// 99% of headers are pre-compiled for you server-side.
// If your submission fails to compile due to a missing header, add it to your submission.

namespace getcracked {

struct string_long {
    char *m_buffer_ptr; // 8 bytes
    size_t m_size;      // 8 bytes
    size_t m_capacity;  // 8 bytes
};

struct string_short {
    static constexpr size_t capacity{23uz};
    char m_buffer[capacity]; // 23 bytes
    unsigned char m_size;    // 1 byte
};

class string {
    using iterator = char *;
    using const_iterator = const char *;

  private:
    union {
        string_short s;
        string_long l;
    } m_data;

    static constexpr size_t string_short_mask = 0x01;
    static constexpr size_t growth_factor = 2;

    bool is_short_string() { return m_data.s.m_size & string_short_mask; }
    // do const overloading for read methods (so const string can use them)
    bool is_short_string() const { return m_data.s.m_size & string_short_mask; }

    size_t get_short_size() { return m_data.s.m_size >> 1; };
    size_t get_short_size() const { return m_data.s.m_size >> 1; };
    void set_short_size(size_t size) { m_data.s.m_size = (size << 1) | string_short_mask; }

    size_t get_long_size() { return m_data.l.m_size; };
    size_t get_long_size() const { return m_data.l.m_size; };
    void set_long_size(size_t size) { m_data.l.m_size = size; }

    void set_size(size_t size) {
        if (is_short_string())
            set_short_size(size);
        else
            set_long_size(size);
    }

    void set_sso_flag() { m_data.s.m_size |= string_short_mask; }
    void turn_off_sso_flag() { m_data.l.m_capacity &= size_t(~string_short_mask); }

    size_t get_long_capacity() { return m_data.l.m_capacity; }
    size_t get_short_capacity() { return string_short::capacity; }

    void set_long_capacity(size_t capacity) {
        assert(!(capacity & 0x01));
        m_data.l.m_capacity = capacity;
    }

    char *allocate_helper(size_t new_capacity) {
        assert(!(new_capacity & 0x01));
        // allocate raw memory
        return static_cast<char *>(operator new(new_capacity));
    }
    void deallocate_helper(char *buffer_ptr) { operator delete(buffer_ptr); }

    // heap
    void construct_slow_path(const char *chars_array, size_t len) {
        size_t bytes_to_alloc = ((len + 1) & 0x01) ? len + 2 : len + 1; // 1B for \0
        m_data.l.m_buffer_ptr = allocate_helper(bytes_to_alloc);

        for (auto i{0uz}; i < len; ++i)
            m_data.l.m_buffer_ptr[i] = chars_array[i];
        m_data.l.m_buffer_ptr[len] = '\0';
        set_long_size(len);
        turn_off_sso_flag();
        set_long_capacity(bytes_to_alloc);
    }

    // stack
    void construct_fast_path(const char *chars_array, size_t len) {
        for (auto i{0uz}; i < len; ++i)
            m_data.s.m_buffer[i] = chars_array[i];
        m_data.s.m_buffer[len] = '\0';
        set_short_size(len);
    }

    bool is_full() { return size() == capacity(); }

  public:
    // ---------------------------- constructors -------------------------

    // default constructor
    string() {
        m_data.s.m_buffer[0] = '\0';
        set_short_size(0);
    }

    // from literal constructor
    string(const char *chars_array) {
        size_t len = strlen(chars_array);
        if (len > 0 && len < string_short::capacity) {
            construct_fast_path(chars_array, len);
        } else {
            construct_slow_path(chars_array, len);
        }
    }

    // copy constructor
    string(const string &other) {
        if (other.is_short_string()) {
            size_t len = other.size();
            for (auto i{0uz}; i < len; ++i)
                m_data.s.m_buffer[i] = other[i];
            set_short_size(len);
            m_data.s.m_buffer[len] = '\0';
        } else {
            m_data.l.m_buffer_ptr = allocate_helper(other.m_data.l.m_capacity);
            size_t len = other.get_long_size();
            for (auto i{0uz}; i < len; ++i)
                m_data.l.m_buffer_ptr[i] = other[i];
            m_data.l.m_buffer_ptr[len] = '\0';
            set_long_size(len);
            set_long_capacity(other.m_data.l.m_capacity);
        }
    }

    // move constructor
    string(string &&other) {
        if (other.is_short_string()) {
            size_t len = other.size();
            for (auto i{0uz}; i < len; ++i)
                m_data.s.m_buffer[i] = other[i];
            set_short_size(len);
            m_data.s.m_buffer[len] = '\0';
            other.m_data.s.m_buffer[0] = '\0';
            other.set_short_size(0);
        } else {
            size_t len = other.get_long_size();
            m_data.l.m_buffer_ptr = std::exchange(other.m_data.l.m_buffer_ptr, nullptr);
            m_data.l.m_size = std::exchange(other.m_data.l.m_size, 0);
            m_data.l.m_capacity = std::exchange(other.m_data.l.m_capacity, 0);
            m_data.l.m_buffer_ptr[len] = '\0';
        }
    }

    // swap
    void swap(string &other) {
        using std::swap;
        // Argument-Dependent Lookup (ADL): 1. friend swap, 2. std::swap
        swap(*this, other);
    }
    friend void swap(string &lhs, string &rhs) {
        // lhs and rhs could have diff active members, can't swap, must use temporary
        auto temp = std::move(lhs.m_data);
        lhs.m_data = std::move(rhs.m_data);
        rhs.m_data = std::move(temp);
    }

    // copy assignment
    string &operator=(const string &other) {
        if (this == &other)
            return *this;

        string(other).swap(*this);
        return *this;
    }

    // move assignment
    string &operator=(string &&other) {
        string(std::move(other)).swap(*this);
        return *this;
    }

    // construct a string from an arbitrary range [first, last)
    // : string() = delegate to default constructor
    template <typename InputIt> string(InputIt first, InputIt last) : string() {
        for (auto it{first}; it != last; ++it) {
            push_back(*it);
        }
    }

    // construct a string from an initializer list
    string(std::initializer_list<char> list) : string{list.begin(), list.end()} {}

    // constructs a string with count copies of the character ch
    string(size_t count, char ch) : string() {
        for (auto i{0uz}; i < count; i++) {
            push_back(ch);
        }
    }

    // destructor
    ~string() {
        if (!is_short_string()) {
            deallocate_helper(m_data.l.m_buffer_ptr);
            m_data.l.m_buffer_ptr = nullptr;
            m_data.l.m_size = 0;
        }
    }

    // ---------------------- capacity functions -------------------------
    // size of the string
    size_t size() { return is_short_string() ? get_short_size() : get_long_size(); }

    // const version
    size_t size() const { return is_short_string() ? get_short_size() : get_long_size(); }

    // capacity
    size_t capacity() {
        if (is_short_string())
            return get_short_capacity() - 1;
        else
            return get_long_capacity() - 1;
    }

    // checks if string is empty
    bool empty() { return size() == 0; }

    // allocate new storage
    void reserve(size_t new_capacity) {
        size_t current_capacity = capacity();
        size_t current_size = size();

        if (new_capacity <= current_capacity || new_capacity < string_short::capacity)
            return;

        // for \0
        ++new_capacity;
        // must be even
        new_capacity = (new_capacity & 0x01) ? new_capacity + 1 : new_capacity;

        char *mem = allocate_helper(new_capacity);
        char *buffer_ptr = data();
        for (auto i{0uz}; i < current_size; i++)
            mem[i] = buffer_ptr[i];

        if (!is_short_string())
            deallocate_helper(buffer_ptr);

        m_data.l.m_buffer_ptr = mem;
        m_data.l.m_capacity = new_capacity;
        // in case moving from short to long representation
        set_long_size(current_size);
        turn_off_sso_flag();
    }

    // ---------------------------- Element Access ------------------------

    // data() return the pointer to the first character of the string
    char *data() {
        // need [0] to convert 'char (*)[23]' to 'char*'
        return is_short_string() ? &m_data.s.m_buffer[0] : m_data.l.m_buffer_ptr;
    }

    // const version
    const char *data() const { return is_short_string() ? &m_data.s.m_buffer[0] : m_data.l.m_buffer_ptr; }

    // Array subscript operator[]
    char &operator[](size_t pos) {
        char *buffer_ptr = data();
        return buffer_ptr[pos];
    }

    // const version
    const char &operator[](size_t pos) const {
        const char *buffer_ptr = data();
        return buffer_ptr[pos];
    }

    // indexed access with bounds checking
    char &at(size_t pos) {
        if (pos < 0 || pos >= size())
            throw std::out_of_range("Index out of bounds");

        char *buffer_ptr = data();
        return buffer_ptr[pos];
    }

    // Returns a reference to the first character of the string
    char &front() {
        char *buffer_ptr = data();
        return buffer_ptr[0];
    }

    // Returns a reference to the last character of the string
    char &back() {
        char *buffer_ptr = data();
        return buffer_ptr[size() - 1];
    }

    // ---------------------------------- Iterators -----------------------------

    char *begin() { return data(); }
    const char *begin() const { return data(); }
    char *end() { return data() + size(); }
    const char *end() const { return data() + size(); }

    // ------------------------------- Modifiers -----------------------------

    // Appends the given character ch to the end of the string
    void push_back(char ch) {
        size_t current_size = size();
        if (is_full()) {
            size_t new_capacity = capacity() * growth_factor;
            reserve(new_capacity);
        }

        char *buffer_ptr = data();
        buffer_ptr[current_size] = ch;
        buffer_ptr[current_size + 1] = '\0';
        set_size(current_size + 1);
    }

    // removes a character from the end of the string
    void pop_back() {
        size_t current_size = size();
        data()[current_size - 1] = '\0';
        set_size(current_size - 1);
    }

    // inserts the characters from the range [first, last)
    // before the element (if any) pointed to by pos
    template <typename InputIt> void insert(const_iterator pos, InputIt first, InputIt last) {
        auto pos_ = const_cast<iterator>(pos); // remove const
        auto first_ = first;
        auto last_ = last;
        if (first >= last)
            return;

        size_t offset = std::distance(begin(), pos_);
        size_t n = std::distance(first, last);
        size_t num_elems_to_shift = std::distance(pos_, end()); // to be after inserted section
        size_t remaining_capacity = capacity() - size();

        // if self-referential insertion (inserting w/ self)
        string temp;
        if (first_ >= begin() && first_ < end() && last_ > begin() && last_ <= end()) {
            for (auto it{first_}; it != last_; ++it)
                temp.push_back(*it);

            first_ = temp.begin();
            last_ = temp.end();
        }

        // ensure enough space when shifting suffix
        if (n > remaining_capacity) {
            size_t needed_capacity = std::max(n - remaining_capacity, 0uz);
            reserve(capacity() + needed_capacity);
            pos_ = std::next(begin(), offset); // re-run since new buffer_ptr
        }

        // objects to displace from [begin(), end()) sequence
        if (n < num_elems_to_shift) {
            // Original: A B C D E F G
            // Insert:           x y

            // copy last n existing char to end e.g. abcde -> abcdede
            // std::copy(first, last, dest)
            std::copy(end() - n, end(), end());
            // Before:  A B C D E F G _ _
            // After:   A B C D E F G F G

            // end() does not change position during these operations (still points to after 1st G)

            // std::copy_backward(first, last, dest_end_exclusive)
            // copy from right to left starting from dest_end_exclusive (though not reversed order!)
            std::copy_backward(pos_, end() - n, end());
            // Before:  A B C D E F G F G
            // After:   A B C D E F E F G
        } else {
            std::copy(pos_, end(), pos_ + n);
        }

        std::copy(first_, last_, pos_);
        set_size(size() + n);
        char *buffer_ptr = data();
        buffer_ptr[size()] = '\0';
    }

    // Removes the characters in the range [first, last)
    iterator erase(const_iterator first, const_iterator last) {
        iterator first_ = const_cast<iterator>(first);
        iterator last_ = const_cast<iterator>(last);
        size_t offset = std::distance(begin(), first_);
        size_t num_chars_to_shift_left = std::distance(last_, end());
        last_ = std::min(last_, end());
        // string chars_to_remove(first_, last_);
        size_t num_chars_erased = std::distance(first_, last_);

        char *buffer_ptr = begin();
        for (auto i{0uz}; i < num_chars_to_shift_left; ++i) {
            buffer_ptr[offset + i] = buffer_ptr[offset + i + num_chars_erased];
        }
        set_size(size() - num_chars_erased);

        buffer_ptr[size()] = '\0';
        // for(auto k{0uz}; k < num_chars_erased; ++k){
        //    buffer_ptr[size() + 1 + k] = chars_to_remove[k];
        // }

        return buffer_ptr + offset;
    }
};

} // namespace getcracked