// ННГУ, ИИТММ, Курс "Алгоритмы и структуры данных"
//
// Copyright (c) Сысоев А.В.
//
//

#ifndef __TDynamicMatrix_H__
#define __TDynamicMatrix_H__

#include <iostream>

using namespace std;

const int MAX_VECTOR_SIZE = 100000000;
const int MAX_MATRIX_SIZE = 10000;

// Динамический вектор - 
// шаблонный вектор на динамической памяти
template<typename T>
class TDynamicVector
{
protected:
  size_t sz;
  T* pMem;
public:
  TDynamicVector(size_t size = 1) : sz(size)
  {
    if (sz == 0)
      throw out_of_range("Vector size should be greater than zero");
    if (sz > MAX_VECTOR_SIZE)
      throw out_of_range("Vector size is too large");
    pMem = new T[sz]();// {}; // У типа T д.б. конструктор по умолчанию
  }
  TDynamicVector(T* arr, size_t s) : sz(s)
  {
    assert(arr != nullptr && "TDynamicVector ctor requires non-nullptr arg");
    pMem = new T[sz];
    std::copy(arr, arr + sz, pMem);
  }
  TDynamicVector(const TDynamicVector& v)
  {
    sz = v.sz;
    pMem = new T[sz];
    std::copy(v.pMem, v.pMem + sz, pMem);
  }
  TDynamicVector(TDynamicVector&& v) noexcept
  {
    pMem = v.pMem;
    sz = v.sz;
    v.pMem = nullptr;
    v.sz = 0;

  }
  ~TDynamicVector() { delete[] pMem; }
   TDynamicVector& operator=(const TDynamicVector& v)
   {
     if (this != &v) {
            T* newMem = new T[v.sz];
            std::copy(v.pMem, v.pMem + v.sz, newMem);
            delete[] pMem;
            pMem = newMem;
            sz = v.sz;
     }
        return *this;
  }
  TDynamicVector& operator=(TDynamicVector&& v) noexcept
  {
     if (this != &v) {
            delete[] pMem;
            pMem = v.pMem;
            sz = v.sz;
            v.pMem = nullptr;
            v.sz = 0;
      }
      return (*this); // заглушка
  }

  size_t size() const noexcept { return sz; }

  // индексация
  T& operator[](size_t ind) { return pMem[ind]; }
  const T& operator[](size_t ind) const
  { return pMem[ind]; }
  // индексация с контролем
  T& at(size_t ind)
  {
        if (ind >= sz) throw std::out_of_range("Index out of range");
        return pMem[ind];
  }
  const T& at(size_t ind) const
  {
        if (ind >= sz) throw std::out_of_range("Index out of range");
        return pMem[ind];
  }

  // сравнение
  bool operator==(const TDynamicVector& v) const noexcept
  {
        if (sz != v.sz) return false;
        for (size_t i = 0; i < sz; ++i) {
            if (pMem[i] != v.pMem[i]) return false;
        }
        return true;
  }
  bool operator!=(const TDynamicVector& v) const noexcept{ return !(*this == v); }
 
  // скалярные операции
TDynamicVector operator+(T val) {
    TDynamicVector r(sz);
    for (size_t i = 0; i < sz; ++i) r.pMem[i] = pMem[i] + val;
    return r;
}

TDynamicVector operator-(T val) {
    TDynamicVector r(sz);
    for (size_t i = 0; i < sz; ++i) r.pMem[i] = pMem[i] - val;
    return r;
}

TDynamicVector operator*(T val) {
    TDynamicVector r(sz);
    for (size_t i = 0; i < sz; ++i) r.pMem[i] = pMem[i] * val;
    return r;
}

// векторные операции
TDynamicVector operator+(const TDynamicVector& v)
{
    if (sz != v.sz) throw std::invalid_argument("sizes mismatch");
    TDynamicVector r(sz);
    for (size_t i = 0; i < sz; ++i) r.pMem[i] = pMem[i] + v.pMem[i];
    return r;
}

TDynamicVector operator-(const TDynamicVector& v)
{
    if (sz != v.sz) throw std::invalid_argument("sizes mismatch");
    TDynamicVector r(sz);
    for (size_t i = 0; i < sz; ++i) r.pMem[i] = pMem[i] - v.pMem[i];
    return r;
}
  T operator*(const TDynamicVector& v) noexcept(noexcept(T()))
  {
        T sum = T();
        for (size_t i = 0; i < sz; ++i) sum += pMem[i] * v.pMem[i];
        return sum;
  }

  friend void swap(TDynamicVector& lhs, TDynamicVector& rhs) noexcept
  {
    std::swap(lhs.sz, rhs.sz);
    std::swap(lhs.pMem, rhs.pMem);
  }

  // ввод/вывод
  friend istream& operator>>(istream& istr, TDynamicVector& v)
  {
    for (size_t i = 0; i < v.sz; i++)
      istr >> v.pMem[i]; // требуется оператор>> для типа T
    return istr;
  }
  friend ostream& operator<<(ostream& ostr, const TDynamicVector& v)
  {
    for (size_t i = 0; i < v.sz; i++)
      ostr << v.pMem[i] << ' '; // требуется оператор<< для типа T
    return ostr;
  }
};


// Динамическая матрица - 
// шаблонная матрица на динамической памяти
template<typename T>
class TDynamicMatrix : TDynamicVector<TDynamicVector<T>>
{
  using TDynamicVector<TDynamicVector<T>>::pMem;
  using TDynamicVector<TDynamicVector<T>>::sz;
public:
  TDynamicMatrix(size_t s = 1) : 
  TDynamicVector<TDynamicVector<T>>(s)
  {
    if (sz > MAX_MATRIX_SIZE)
      throw out_of_range("Matrix size is too large");
    for (size_t i = 0; i < sz; i++)
      pMem[i] = TDynamicVector<T>(sz);
  }

  using TDynamicVector<TDynamicVector<T>>::operator[];

  // сравнение
  bool operator==(const TDynamicMatrix& m) const noexcept
  {
       if (sz != m.sz) return false;
        return pMem == m.pMem;
  }

  // матрично-скалярные операции
  TDynamicMatrix operator*(const T& val)
  {
        TDynamicMatrix r(sz);
        for (size_t i = 0; i < sz; ++i) r.pMem[i] = pMem[i] * val;
        return r;
  }

  // матрично-векторные операции
  TDynamicVector<T> operator*(const TDynamicVector<T>& v)
  {
        if (sz != v.size()) throw std::invalid_argument("Dimensions mismatch");
        TDynamicVector<T> r(sz);
        for (size_t i = 0; i < sz; ++i) {
            T sum = T();
            for (size_t j = 0; j < sz; ++j) sum += pMem[i][j] * v[j];
            r[i] = sum;
        }
        return r;
  }

  // матрично-матричные операции
  TDynamicMatrix operator+(const TDynamicMatrix& m)
  {
        if (sz != m.sz) throw std::invalid_argument("Dimensions mismatch");
            TDynamicMatrix r(sz);
            for (size_t i = 0; i < sz; ++i) r.pMem[i] = pMem[i] + m.pMem[i];
            return r;
  }
  TDynamicMatrix operator-(const TDynamicMatrix& m)
  {
        if (sz != m.sz) throw std::invalid_argument("Dimensions mismatch");
            TDynamicMatrix r(sz);
            for (size_t i = 0; i < sz; ++i) r.pMem[i] = pMem[i] - m.pMem[i];
            return r;
  }
  TDynamicMatrix operator*(const TDynamicMatrix& m)
  {
        if (sz != m.sz) throw std::invalid_argument("Dimensions mismatch");
            TDynamicMatrix r(sz);
            for (size_t i = 0; i < sz; ++i) {
                for (size_t j = 0; j < sz; ++j) {
                    T sum = T();
                    for (size_t k = 0; k < sz; ++k) sum += pMem[i][k] * m.pMem[k][j];
                    r.pMem[i][j] = sum;
            }
        }
        return r;
  }

  // ввод/вывод
  friend istream& operator>>(istream& istr, TDynamicMatrix& v)
  {
  for (size_t i = 0; i < v.sz; ++i) istr >> v.pMem[i];
        return istr;

  }
  friend ostream& operator<<(ostream& ostr, const TDynamicMatrix& v)
  {
   for (size_t i = 0; i < v.sz; ++i) ostr << v.pMem[i] << '\n';
        return ostr;
  }
};

#endif
