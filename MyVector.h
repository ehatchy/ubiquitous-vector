#pragma once

#include <initializer_list>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

// My wip impl of a vector class
class MyVector {
public:
  // size & default ctor
  explicit MyVector(int size = 0);
  // list ctor
  MyVector(std::initializer_list<double> list);
  // cctor
  MyVector(const MyVector &other);
  // dtor
  ~MyVector();
  // op=
  MyVector &operator=(const MyVector &other);

  // size getter
  int size() const { return m_size; }
  // element getter at index
  double get(int index) const;
  // element setter at index throws std::out_of_range if index is invalid
  void set(int index, double value);

  // op[] read/write throws std::out_of_range if index is invalid
  double &operator[](int index);
  // op[] read throws std:out_of_range if index is invalid
  const double &operator[](int index) const;

private:
  // range check throws std::out_of_range if index is invalid
  void checkIndex(int index) const;

  // amount of elements in vector
  int m_size;
  // array on the heap holding elements
  double *pItems;
};

// op<< prints as [1.1, 2.2, 3.3]
std::ostream &operator<<(std::ostream &os, const MyVector &v);
