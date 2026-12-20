// ННГУ, ИИТММ, Курс "Алгоритмы и структуры данных"
//
// Copyright (c) Сысоев А.В.
//
#ifndef TDynamicMatrix_H
#define TDynamicMatrix_H
#include <iostream>
#include <algorithm>
#include <stdexcept>
#include <cassert>
using namespace std;
const int MAX_VECTOR_SIZE = 100000000;
const int MAX_MATRIX_SIZE = 10000;

// ============ ДИНАМИЧЕСКИЙ ВЕКТОР ============
template <typename T>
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
            throw out_of_range("Vector size too large");
        pMem = new T[sz]();
    }
    TDynamicVector(T* arr, size_t s) : sz(s)
    {
        assert(arr != nullptr && "TDynamicVector ctor requires non-nullptr arg");
        pMem = new T[sz];
        std::copy(arr, arr + sz, pMem);
    }
    TDynamicVector(const TDynamicVector& v) : sz(v.sz)
    {
        pMem = new T[sz];
        std::copy(v.pMem, v.pMem + sz, pMem);
    }
    TDynamicVector(TDynamicVector&& v) noexcept : sz(v.sz), pMem(v.pMem)
    {
        v.sz = 0;
        v.pMem = nullptr;
    }
    ~TDynamicVector()
    {
        delete[] pMem;
    }
    TDynamicVector& operator=(const TDynamicVector& v)
    {
        if (this == &v) return *this;
        delete[] pMem;
        sz = v.sz;
        pMem = new T[sz];
        std::copy(v.pMem, v.pMem + sz, pMem);
        return *this;
    }
    TDynamicVector& operator=(TDynamicVector&& v) noexcept
    {
        if (this == &v) return *this;
        delete[] pMem;
        sz = v.sz;
        pMem = v.pMem;
        v.sz = 0;
        v.pMem = nullptr;
        return *this;
    }
    size_t size() const noexcept { return sz; }
    T& operator[](size_t ind) { return pMem[ind]; }
    const T& operator[](size_t ind) const { return pMem[ind]; }
    T& at(size_t ind)
    {
        if (ind >= sz) throw out_of_range("Index out of range");
        return pMem[ind];
    }
    const T& at(size_t ind) const
    {
        if (ind >= sz) throw out_of_range("Index out of range");
        return pMem[ind];
    }
    bool operator==(const TDynamicVector& v) const noexcept
    {
        if (sz != v.sz) return false;
        for (size_t i = 0; i < sz; i++)
            if (!(pMem[i] == v.pMem[i])) return false;
        return true;
    }
    bool operator!=(const TDynamicVector& v) const noexcept
    {
        return !(*this == v);
    }
    TDynamicVector operator+(T val)
    {
        TDynamicVector res(sz);
        for (size_t i = 0; i < sz; i++) res.pMem[i] = pMem[i] + val;
        return res;
    }
    TDynamicVector operator-(T val)
    {
        TDynamicVector res(sz);
        for (size_t i = 0; i < sz; i++) res.pMem[i] = pMem[i] - val;
        return res;
    }
    TDynamicVector operator*(T val)
    {
        TDynamicVector res(sz);
        for (size_t i = 0; i < sz; i++) res.pMem[i] = pMem[i] * val;
        return res;
    }
    TDynamicVector operator+(const TDynamicVector& v)
    {
        if (sz != v.sz) throw out_of_range("Size mismatch");
        TDynamicVector res(sz);
        for (size_t i = 0; i < sz; i++) res.pMem[i] = pMem[i] + v.pMem[i];
        return res;
    }
    TDynamicVector operator-(const TDynamicVector& v)
    {
        if (sz != v.sz) throw out_of_range("Size mismatch");
        TDynamicVector res(sz);
        for (size_t i = 0; i < sz; i++) res.pMem[i] = pMem[i] - v.pMem[i];
        return res;
    }
    T operator*(const TDynamicVector& v)
    {
        if (sz != v.sz) throw out_of_range("Size mismatch");
        T res = T();
        for (size_t i = 0; i < sz; i++) res += pMem[i] * v.pMem[i];
        return res;
    }
    friend void swap(TDynamicVector& lhs, TDynamicVector& rhs) noexcept
    {
        std::swap(lhs.sz, rhs.sz);
        std::swap(lhs.pMem, rhs.pMem);
    }
    friend istream& operator>>(istream& istr, TDynamicVector& v)
    {
        for (size_t i = 0; i < v.sz; i++) istr >> v.pMem[i];
        return istr;
    }
    friend ostream& operator<<(ostream& ostr, const TDynamicVector& v)
    {
        for (size_t i = 0; i < v.sz; i++) ostr << v.pMem[i] << ' ';
        return ostr;
    }
};

// ============ ДИНАМИЧЕСКАЯ МАТРИЦА ============
template <typename T>
class TDynamicMatrix : private TDynamicVector<TDynamicVector<T>>
{
    using Base = TDynamicVector<TDynamicVector<T>>;
    using Base::pMem;
    using Base::sz;
public:
    // открываем только то, что безопасно (не требует преобразования this->Base)
    using Base::size;
    using Base::operator[];

    TDynamicMatrix(size_t s = 1) : Base(s)
    {
        if (s > MAX_MATRIX_SIZE) throw out_of_range("Matrix size too large");
        for (size_t i = 0; i < sz; i++)
            pMem[i] = TDynamicVector<T>(sz);
    }
    // ЯВНЫЕ конструктор копирования / перемещения / присваивания —
    // чтобы компилятор не лез в private-базу через недоступное преобразование
    TDynamicMatrix(const TDynamicMatrix& m) : Base(m) {}
    TDynamicMatrix(TDynamicMatrix&& m) noexcept : Base(std::move(m)) {}
    TDynamicMatrix& operator=(const TDynamicMatrix& m)
    {
        if (this == &m) return *this;
        Base::operator=(m);
        return *this;
    }
    TDynamicMatrix& operator=(TDynamicMatrix&& m) noexcept
    {
        if (this == &m) return *this;
        Base::operator=(std::move(m));
        return *this;
    }

    bool operator==(const TDynamicMatrix& m) const noexcept
    {
        return Base::operator==(m);
    }
    bool operator!=(const TDynamicMatrix& m) const noexcept
    {
        return !(*this == m);
    }

    // матрица * число
    TDynamicMatrix operator*(const T& val)
    {
        TDynamicMatrix res(sz);
        for (size_t i = 0; i < sz; i++)
            res.pMem[i] = pMem[i] * val;
        return res;
    }
    // матрица * вектор = вектор
    TDynamicVector<T> operator*(const TDynamicVector<T>& v)
    {
        if (v.size() != sz) throw out_of_range("Size mismatch");
        TDynamicVector<T> res(sz);
        for (size_t i = 0; i < sz; i++)
            res[i] = pMem[i] * v;
        return res;
    }
    // матрица + матрица
    TDynamicMatrix operator+(const TDynamicMatrix& m)
    {
        if (sz != m.sz) throw out_of_range("Size mismatch");
        TDynamicMatrix res(sz);
        for (size_t i = 0; i < sz; i++)
            res.pMem[i] = pMem[i] + m.pMem[i];
        return res;
    }
    // матрица - матрица
    TDynamicMatrix operator-(const TDynamicMatrix& m)
    {
        if (sz != m.sz) throw out_of_range("Size mismatch");
        TDynamicMatrix res(sz);
        for (size_t i = 0; i < sz; i++)
            res.pMem[i] = pMem[i] - m.pMem[i];
        return res;
    }
    // матрица * матрица
    TDynamicMatrix operator*(const TDynamicMatrix& m)
    {
        if (sz != m.sz) throw out_of_range("Size mismatch");
        TDynamicMatrix res(sz);
        for (size_t i = 0; i < sz; i++)
            for (size_t j = 0; j < sz; j++)
            {
                T sum = T();
                for (size_t k = 0; k < sz; k++)
                    sum += pMem[i][k] * m.pMem[k][j];
                res.pMem[i][j] = sum;
            }
        return res;
    }
    friend istream& operator>>(istream& istr, TDynamicMatrix& v)
    {
        for (size_t i = 0; i < v.sz; i++) istr >> v.pMem[i];
        return istr;
    }
    friend ostream& operator<<(ostream& ostr, const TDynamicMatrix& v)
    {
        for (size_t i = 0; i < v.sz; i++) ostr << v.pMem[i] << endl;
        return ostr;
    }
};
#endif