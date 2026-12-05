// Vector data structure
#pragma once

#include <algorithm>

template <typename T>
class Vector {
public:
  using iterator = T*;
  using const_iterator = const T*;

  explicit Vector(int size = 0) : size_{size}, capacity_{size + SPARE_CAPACITY} {
    data_ = new T[capacity_];
  }

  // copy constructor
  Vector(const Vector& that) : size_{that.size_}, capacity_{that.capacity_}, data_{nullptr} {
    data_ = new T[capacity_];
    for (int i{0}; i < size_; ++i) {
      data_[i] = that[i];
    }
  }

  // copy operator
  Vector& operator=(const Vector& that) {
    Vector copy = that;
    std::swap(*this, copy);
    return *this;
  }

  // move constructor
  Vector(Vector&& that) : size_{that.size_}, capacity_{that.capacity_}, data_{that.data_} {
    that.data_ = nullptr;
    that.size_ = 0;
    that.capacity_ = 0;
  }

  // move operator
  Vector& operator=(Vector&& that) {
    std::swap(size_, that.size_);
    std::swap(capacity_, that.capacity_);
    std::swap(data_, that.data_);
    return *this;
  }

  ~Vector() { delete[] data_; }

  void resize(int size) {
    if (size > capacity_) reserve(2 * size);
    size_ = size;
  }

  void reserve(int capacity) {
    if (capacity < size_) return;

    T* newData = new T[capacity];
    for (int i{0}; i < size_; ++i) {
      newData[i] = data_[i];
    }
    capacity_ = capacity;
    std::swap(data_, newData);
    delete[] newData;
  }

  T& operator[](int index) { return data_[index]; }

  const T& operator[](int index) const { return data_[index]; }

  int size() const { return size_; }

  bool empty() const { return size() == 0; }

  int capacity() const { return capacity_; }

  void push_back(const T& x) {
    if (size_ == capacity_) reserve(2 * capacity_ + 1);
    data_[size_++] = x;
  }

  void puch_back(T&& x) {
    if (size_ == capacity_) reserve(2 * capacity_ + 1);
    data_[size_++] = std::move(x);
  }

  void pop_back() { --size_; }

  const T& back() const { return data_[size_ - 1]; }

  iterator begin() { return &data_[0]; }

  const_iterator begin() const { return &data_[0]; }

  iterator end() { return &data_[size_]; }

  const_iterator end() const { return &data_[size_]; }

private:
  int size_;
  int capacity_;
  T* data_;
  static const int SPARE_CAPACITY{16};
};
