#include "MyVector.h"

MyVector::MyVector(int size) : m_size(size), pItems(nullptr) {
  if (size < 0) {
    std::stringstream ss;
    ss << "MyVector(): size[" << size << "] must not be negative";
    throw std::length_error(ss.str());
  }
  if (size > 0) {
    pItems = new double[size]();
  }
}

MyVector::MyVector(std::initializer_list<double> list) : MyVector(static_cast<int>(list.size())) {
  int i = 0;
  for (double value : list) {
    pItems[i++] = value;
  }
}

MyVector::MyVector(const MyVector &other) : MyVector(other.m_size) {
  for (int i = 0; i < m_size; i++) {
    pItems[i] = other.pItems[i];
  }
}

MyVector::~MyVector() { delete[] pItems; }

MyVector &MyVector::operator=(const MyVector &other) {
  if (this != &other) {
    delete[] pItems;
    m_size = other.m_size;
    pItems = (m_size > 0) ? new double[m_size] : nullptr;
    for (int i = 0; i < m_size; i++) {
      pItems[i] = other.pItems[i];
    }
  }
  return *this;
}

double MyVector::get(int index) const {
  checkIndex(index);
  return pItems[index];
}

void MyVector::set(int index, double value) {
  checkIndex(index);
  pItems[index] = value;
}

double &MyVector::operator[](int index) {
  checkIndex(index);
  return pItems[index];
}

const double &MyVector::operator[](int index) const {
  checkIndex(index);
  return pItems[index];
}

void MyVector::checkIndex(int index) const {
  if (index < 0 || index >= m_size) {
    std::stringstream ss;
    ss << "MyVector: index[" << index << "] out of range [0.." << m_size - 1
       << "]";
    throw std::out_of_range(ss.str());
  }
}

std::ostream &operator<<(std::ostream &os, const MyVector &v) {
  os << "[";
  for (int i = 0; i < v.size(); i++) {
    os << (i > 0 ? ", " : "") << v.get(i);
  }
  return os << "]";
}
