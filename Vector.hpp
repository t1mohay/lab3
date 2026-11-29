#include <compare>
#include <cstddef>
#include <new>
#include <stdexcept>
#include <utility>
#include <iterator>
#include <concepts>
#include <type_traits>

template <typename T>
concept Numeric =
    (std::integral<T> || std::floating_point<T>) &&
    !std::same_as<std::remove_cv_t<T>, bool> &&
    !std::same_as<std::remove_cv_t<T>, char> &&
    !std::same_as<std::remove_cv_t<T>, wchar_t> &&
    !std::same_as<std::remove_cv_t<T>, char8_t> &&
    !std::same_as<std::remove_cv_t<T>, char16_t> &&
    !std::same_as<std::remove_cv_t<T>, char32_t>;

template <Numeric T>
class Vector {
public:
    using value_type = T;
    using size_type = std::size_t;
    using reference = T&;
    using const_reference = const T&;
    using pointer = T*;
    using const_pointer = const T*;

    class Iterator {
    public:
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;
        using iterator_category = std::random_access_iterator_tag;

        Iterator() noexcept = default;
        explicit Iterator(pointer ptr) noexcept : ptr_(ptr) {}

        reference operator*() const noexcept {
            return *ptr_;
        }

        pointer operator->() const noexcept {
            return ptr_;
        }

        reference operator[](difference_type offset) const noexcept {
            return ptr_[offset];
        }

        Iterator& operator++() noexcept {
            ++ptr_;
            return *this;
        }

        Iterator operator++(int) noexcept {
            Iterator old = *this;
            ++(*this);
            return old;
        }

        Iterator& operator--() noexcept {
            --ptr_;
            return *this;
        }

        Iterator operator--(int) noexcept {
            Iterator old = *this;
            --(*this);
            return old;
        }

        Iterator& operator+=(difference_type offset) noexcept {
            ptr_ += offset;
            return *this;
        }

        Iterator& operator-=(difference_type offset) noexcept {
            ptr_ -= offset;
            return *this;
        }

        friend Iterator operator+(Iterator it, difference_type offset) noexcept {
            it += offset;
            return it;
        }

        friend Iterator operator+(difference_type offset, Iterator it) noexcept {
            it += offset;
            return it;
        }

        friend Iterator operator-(Iterator it, difference_type offset) noexcept {
            it -= offset;
            return it;
        }

        friend difference_type operator-(Iterator left, Iterator right) noexcept {
            return left.ptr_ - right.ptr_;
        }

        auto operator<=>(const Iterator&) const noexcept = default;

    private:
        pointer ptr_ = nullptr;
    };

    Vector() noexcept = default;

    Vector(const Vector& other) {
        if (other.size_ == 0) {
            return;
        }

        pointer new_data = allocate_raw(other.size_);
        size_type constructed = 0;

        try {
            for (; constructed < other.size_; ++constructed) {
                new (new_data + constructed) T(other.data_[constructed]);
            }
        } catch (...) {
            for (size_type i = 0; i < constructed; ++i) {
                new_data[i].~T();
            }
            deallocate_raw(new_data);
            throw;
        }

        data_ = new_data;
        size_ = other.size_;
        capacity_ = other.size_;
    }

    Vector(Vector&& other) noexcept
        : data_(other.data_)
        , size_(other.size_)
        , capacity_(other.capacity_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    Vector& operator=(const Vector& other) {
        if (this == &other) {
            return *this;
        }

        pointer new_data = allocate_raw(other.size_);
        size_type constructed = 0;

        try {
            for (; constructed < other.size_; ++constructed) {
                new (new_data + constructed) T(other.data_[constructed]);
            }
        } catch (...) {
            for (size_type i = 0; i < constructed; ++i) {
                new_data[i].~T();
            }
            deallocate_raw(new_data);
            throw;
        }

        destroy_range(0, size_);
        deallocate_raw(data_);

        data_ = new_data;
        size_ = other.size_;
        capacity_ = other.size_;
        return *this;
    }

    Vector& operator=(Vector&& other) noexcept {
        if (this == &other) {
            return *this;
        }

        destroy_range(0, size_);
        deallocate_raw(data_);

        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;

        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
        return *this;
    }

    ~Vector() noexcept {
        destroy_range(0, size_);
        deallocate_raw(data_);
    }

    
    void clear() noexcept {
        destroy_range(0, size_);
        size_ = 0;
    }

    void pop_back() noexcept {
        if (size_ > 0) {
            --size_;
            data_[size_].~T();
        }
    }

    void reserve(size_type new_cap) {
        if (new_cap <= capacity_) {
            return;
        }
        reallocate(new_cap);
    }

    void push_back(const T& value) {
        if (size_ == capacity_) {
            reserve(capacity_ == 0 ? 1 : capacity_ * 2);
        }
        new (data_ + size_) T(value);
        ++size_;
    }

    void push_back(T&& value) {
        if (size_ == capacity_) {
            reserve(capacity_ == 0 ? 1 : capacity_ * 2);
        }
        new (data_ + size_) T(std::move(value));
        ++size_;
    }

    size_type size() const noexcept {
        return size_;
    }

    size_type capacity() const noexcept {
        return capacity_;
    }

    bool empty() const noexcept {
        return size_ == 0;
    }

    Iterator begin() noexcept {
        return Iterator(data_);
    }

    Iterator end() noexcept {
        return Iterator(data_ + size_);
    }

    reference front() noexcept {
        return data_[0];
    }

    const_reference front() const noexcept {
        return data_[0];
    }

    reference back() noexcept {
        return data_[size_ - 1];
    }

    const_reference back() const noexcept {
        return data_[size_ - 1];
    }

    reference operator[](size_type index) noexcept {
        return data_[index];
    }

    const_reference operator[](size_type index) const noexcept {
        return data_[index];
    }

    reference at(size_type index) {
        if (index >= size_) {
            throw std::out_of_range("Vector::at: index out of range");
        }
        return data_[index];
    }

    const_reference at(size_type index) const {
        if (index >= size_) {
            throw std::out_of_range("Vector::at: index out of range");
        }
        return data_[index];
    }

private:
    T* data_ = nullptr;
    size_type size_ = 0;
    size_type capacity_ = 0;

    static T* allocate_raw(size_type n) {
        if (n == 0) {
            return nullptr;
        }
        return static_cast<T*>(::operator new(n * sizeof(T)));
    }

    static void deallocate_raw(T* ptr) noexcept {
        ::operator delete(ptr);
    }

    void destroy_range(size_type from, size_type to) noexcept {
        for (size_type i = from; i < to; ++i) {
            data_[i].~T();
        }
    }

    void reallocate(size_type new_cap) {
        T* new_data = allocate_raw(new_cap);
        size_type constructed = 0;

        try {
            for (; constructed < size_; ++constructed) {
                new (new_data + constructed) T(std::move_if_noexcept(data_[constructed]));
            }
        } catch (...) {
            for (size_type i = 0; i < constructed; ++i) {
                new_data[i].~T();
            }
            deallocate_raw(new_data);
            throw;
        }

        destroy_range(0, size_);
        deallocate_raw(data_);

        data_ = new_data;
        capacity_ = new_cap;
    }
};
