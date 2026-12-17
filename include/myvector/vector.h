#ifndef MY_VECTOR_H
#define MY_VECTOR_H

#include <cstddef>
#include <memory>
#include <stdexcept>
#include <utility>

template <typename T>
class MyVector {
private:
    std::allocator<T> alloc_;
    T* data_ = nullptr;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;

    void swap(MyVector& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }

    std::size_t next_capacity() const {
        const auto limit = alloc_.max_size();
        if (size_ == limit) {
            throw std::length_error("MyVector is full");
        }
        if (capacity_ == 0) return 1;
        return capacity_ > limit / 2 ? limit : capacity_ * 2;
    }

public:
    MyVector() = default;

    MyVector(const MyVector& other) : MyVector() {
        reserve(other.size_);
        for (std::size_t i = 0; i < other.size_; ++i) {
            push_back(other.data_[i]);
        }
    }

    MyVector(MyVector&& other) noexcept {
        swap(other);
    }

    // The parameter is copied or moved before replacing the old storage.
    MyVector& operator=(MyVector other) noexcept {
        swap(other);
        return *this;
    }

    ~MyVector() {
        clear();
        if (data_) alloc_.deallocate(data_, capacity_);
    }

    void reserve(std::size_t count) {
        if (count <= capacity_) return;
        if (count > alloc_.max_size()) {
            throw std::length_error("Capacity too large");
        }

        // The temporary cleans up any elements built before an exception.
        MyVector temp;
        temp.data_ = alloc_.allocate(count);
        temp.capacity_ = count;
        for (std::size_t i = 0; i < size_; ++i) {
            alloc_.construct(temp.data_ + i, std::move_if_noexcept(data_[i]));
            ++temp.size_;
        }
        swap(temp);
    }

    void push_back(T value) {
        if (size_ == capacity_) reserve(next_capacity());
        alloc_.construct(data_ + size_, std::move_if_noexcept(value));
        ++size_;
    }

    void pop_back() {
        if (size_ > 0) {
            --size_;
            alloc_.destroy(data_ + size_);
        }
    }

    void clear() {
        while (size_ > 0) pop_back();
    }

    T& operator[](std::size_t index) { return data_[index]; }

    std::size_t size() const { return size_; }
    std::size_t capacity() const { return capacity_; }
    bool empty() const { return size_ == 0; }
};

#endif
