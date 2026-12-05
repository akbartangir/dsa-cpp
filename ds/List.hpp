#pragma once

template <typename T>
class List {
public:
  List(T data) : data_{data}, next_{nullptr} {}
  T data_;
  T* next_;
};
