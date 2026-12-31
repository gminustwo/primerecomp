#pragma once

#include "types.h"

namespace rstl {

// Into containers whose elements lie in a row.
template < typename T, typename Container, typename Alloc >
class const_pointer_iterator {
public:
  inline const_pointer_iterator() : mCurrent(nullptr) {}
  inline const_pointer_iterator(const T* item) : mCurrent(const_cast< T* >(item)) {}

  inline const T* get_pointer() const { return mCurrent; }
  inline const T& operator*() const { return *mCurrent; }
  inline const T* operator->() const { return mCurrent; }
  inline const_pointer_iterator& operator++() {
    ++mCurrent;
    return *this;
  }
  inline const_pointer_iterator& operator--() {
    --mCurrent;
    return *this;
  }
  inline const_pointer_iterator operator+(long n) const { return const_pointer_iterator(mCurrent + n); }
  inline const_pointer_iterator operator-(long n) const { return const_pointer_iterator(mCurrent - n); }
  inline long operator-(const const_pointer_iterator& other) const { return mCurrent - other.mCurrent; }
  inline bool operator==(const const_pointer_iterator& other) const { return mCurrent == other.mCurrent; }
  inline bool operator!=(const const_pointer_iterator& other) const { return mCurrent != other.mCurrent; }

protected:
  T* mCurrent;
};

template < typename T, typename Container, typename Alloc >
class pointer_iterator : public const_pointer_iterator< T, Container, Alloc > {
  typedef const_pointer_iterator< T, Container, Alloc > base;

public:
  inline pointer_iterator() {}
  inline pointer_iterator(T* item) : base(item) {}

  inline T* get_pointer() const { return this->mCurrent; }
  inline T& operator*() const { return *this->mCurrent; }
  inline T* operator->() const { return this->mCurrent; }
  inline pointer_iterator& operator++() {
    ++this->mCurrent;
    return *this;
  }
  inline pointer_iterator& operator--() {
    --this->mCurrent;
    return *this;
  }
  inline pointer_iterator operator+(long n) const { return pointer_iterator(this->mCurrent + n); }
  inline pointer_iterator operator-(long n) const { return pointer_iterator(this->mCurrent - n); }
  inline long operator-(const base& other) const { return this->mCurrent - other.get_pointer(); }
};

// Into strings: by position, because writing may move the text.
template < typename T, typename Container, typename Alloc >
class const_linear_iterator {
public:
  inline const_linear_iterator(const Container* owner, ulong pos)
  : mOwner(const_cast< Container* >(owner)), mPos(pos) {}

  inline ulong get_position() const { return mPos; }
  inline const T& operator*() const { return mOwner->data()[mPos]; }
  inline const_linear_iterator& operator++() {
    ++mPos;
    return *this;
  }
  inline const_linear_iterator& operator--() {
    --mPos;
    return *this;
  }
  inline const_linear_iterator operator+(long n) const { return const_linear_iterator(mOwner, mPos + n); }
  inline const_linear_iterator operator-(long n) const { return const_linear_iterator(mOwner, mPos - n); }
  inline long operator-(const const_linear_iterator& other) const { return mPos - other.mPos; }
  inline bool operator==(const const_linear_iterator& other) const {
    return mOwner == other.mOwner && mPos == other.mPos;
  }
  inline bool operator!=(const const_linear_iterator& other) const { return !(*this == other); }

protected:
  Container* mOwner;
  ulong mPos;
};

template < typename T, typename Container, typename Alloc >
class linear_iterator : public const_linear_iterator< T, Container, Alloc > {
  typedef const_linear_iterator< T, Container, Alloc > base;

public:
  inline linear_iterator(Container* owner, ulong pos) : base(owner, pos) {}

  inline T& operator*() const { return this->mOwner->nc_data()[this->mPos]; }
  inline linear_iterator& operator++() {
    ++this->mPos;
    return *this;
  }
  inline linear_iterator& operator--() {
    --this->mPos;
    return *this;
  }
  inline linear_iterator operator+(long n) const { return linear_iterator(this->mOwner, this->mPos + n); }
  inline linear_iterator operator-(long n) const { return linear_iterator(this->mOwner, this->mPos - n); }
  inline long operator-(const base& other) const { return this->mPos - other.get_position(); }
};

// One value, over and over.
template < typename T >
class const_counting_iterator {
public:
  inline const_counting_iterator(const T* value, ulong count) : mValue(value), mCount(count) {}

  inline const T& operator*() const { return *mValue; }
  inline const_counting_iterator& operator++() {
    ++mCount;
    return *this;
  }
  inline const_counting_iterator operator+(long n) const {
    return const_counting_iterator(mValue, mCount + n);
  }
  inline long operator-(const const_counting_iterator& other) const { return mCount - other.mCount; }
  inline bool operator==(const const_counting_iterator& other) const {
    return mValue == other.mValue && mCount == other.mCount;
  }
  inline bool operator!=(const const_counting_iterator& other) const { return !(*this == other); }

private:
  const T* mValue;
  ulong mCount;
};

// Stands one past what it gives.
template < typename It >
class reverse_iterator {
public:
  inline explicit reverse_iterator(const It& base) : mBase(base) {}

  inline const It& base() const { return mBase; }
  inline decltype(auto) operator*() const { return *(mBase - 1); }
  inline reverse_iterator& operator++() {
    --mBase;
    return *this;
  }
  inline reverse_iterator operator+(long n) const { return reverse_iterator(mBase - n); }
  inline long operator-(const reverse_iterator& other) const { return other.mBase - mBase; }
  inline bool operator==(const reverse_iterator& other) const { return mBase == other.mBase; }
  inline bool operator!=(const reverse_iterator& other) const { return !(*this == other); }

private:
  It mBase;
};

} // namespace rstl
