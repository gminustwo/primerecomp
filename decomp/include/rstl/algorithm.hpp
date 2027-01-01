#pragma once

#include "rstl/construct.hpp"
#include "rstl/pair.hpp"
#include "types.h"

namespace rstl {

template < typename T >
inline const T& min_val(const T& a, const T& b) {
  return b < a ? b : a;
}

template < typename T >
inline const T& max_val(const T& a, const T& b) {
  return a < b ? b : a;
}

template < typename T >
inline T copy_of(const T& item) {
  return item;
}

template < typename T >
inline void swap(T& a, T& b) {
  T old(rstl::move(a));
  a = rstl::move(b);
  b = rstl::move(old);
}

template < typename T >
struct less {
  inline bool operator()(const T& a, const T& b) const { return a < b; }
};

template < typename T >
struct greater {
  inline bool operator()(const T& a, const T& b) const { return a > b; }
};

// Iterators are compared by where they point.
template < typename T >
inline T* __get_pointer(T* it) {
  return it;
}
template < typename It >
inline auto __get_pointer(const It& it) -> decltype(it.get_pointer()) {
  return it.get_pointer();
}

// Of equal elements in a row only the first stays; returns the new end.
template < typename It, typename Equal >
inline It unique(It first, It last, Equal equal) {
  if (first == last) {
    return last;
  }
  It to = first;
  for (It at = first + 1; at != last; ++at) {
    if (!equal(*to, *at)) {
      *++to = *at;
    }
  }
  return to + 1;
}

// The first element that doesn't come before key.
template < typename It, typename K, typename Cmp >
inline It lower_bound(It first, It last, const K& key, Cmp cmp) {
  long count = last - first;
  while (count > 0) {
    const long half = count / 2;
    const It middle = first + half;
    if (cmp(*middle, key)) {
      first = middle + 1;
      count = count - half - 1;
    } else {
      count = half;
    }
  }
  return first;
}

// The first element that comes after key.
template < typename It, typename K, typename Cmp >
inline It upper_bound(It first, It last, const K& key, Cmp cmp) {
  long count = last - first;
  while (count > 0) {
    const long half = count / 2;
    const It middle = first + half;
    if (cmp(key, *middle)) {
      count = half;
    } else {
      first = middle + 1;
      count = count - half - 1;
    }
  }
  return first;
}

// All that equal key: the first of them and the one after the last.
template < typename It, typename K, typename Cmp >
inline pair< It, It > equal_range(It first, It last, const K& key, Cmp cmp) {
  long count = last - first;
  while (count > 0) {
    const long half = count / 2;
    const It middle = first + half;
    if (cmp(*middle, key)) {
      first = middle + 1;
      count = count - half - 1;
    } else if (cmp(key, *middle)) {
      count = half;
    } else {
      return pair< It, It >(rstl::lower_bound(first, middle, key, cmp),
                            rstl::upper_bound(middle + 1, first + count, key, cmp));
    }
  }
  return pair< It, It >(first, first);
}

// How many there are, for iterators that only go forward.
template < typename It >
inline int distance(It first, It last) {
  int n = 0;
  for (; first != last; ++first) {
    ++n;
  }
  return n;
}

template < typename It, typename T >
const It find(It first, It last, const T& value) {
  for (; first != last; ++first) {
    if (*first == value) {
      break;
    }
  }
  return first;
}

// Moves what stays to the front; returns the new end.
template < typename It, typename T >
const It remove(It first, It last, const T& value) {
  It to = find(first, last, value);
  if (to != last) {
    It at = to;
    for (++at; at != last; ++at) {
      if (!(*at == value)) {
        *to = *at;
        ++to;
      }
    }
  }
  return to;
}

// The first two items that differ, or the first range's end with what the other has there.
template < typename It, typename OtherIt >
const pair< It, OtherIt > mismatch(It first, It last, OtherIt other) {
  while (first != last && *first == *other) {
    ++first;
    ++other;
  }
  return pair< It, OtherIt >(first, other);
}

// The element that equals key, or last.
template < typename It, typename K, typename Cmp >
inline const It binary_find(It first, It last, const K& key, Cmp cmp) {
  const It it = rstl::lower_bound(first, last, key, cmp);
  return it == last || cmp(key, *it) ? last : it;
}

template < typename T, typename Cmp >
void __sort3(T& a, T& b, T& c, const Cmp& cmp) {
  if (cmp(b, a)) {
    rstl::swap(a, b);
  }
  if (cmp(c, b)) {
    T item(rstl::move(c));
    c = rstl::move(b);
    if (cmp(item, a)) {
      b = rstl::move(a);
      a = rstl::move(item);
    } else {
      b = rstl::move(item);
    }
  }
}

template < typename T >
void __sort3(T& a, T& b, T& c) {
  if (b < a) {
    rstl::swap(a, b);
  }
  if (c < b) {
    T item(rstl::move(c));
    c = rstl::move(b);
    if (item < a) {
      b = rstl::move(a);
      a = rstl::move(item);
    } else {
      b = rstl::move(item);
    }
  }
}

template < typename It, typename Cmp >
void __insertion_sort(It first, It last, const Cmp& cmp) {
  for (It next = first + 1; __get_pointer(next) < __get_pointer(last); ++next) {
    auto item = rstl::copy_of(*next);
    It to = next;
    while (__get_pointer(to) > __get_pointer(first) && cmp(item, *(to - 1))) {
      *to = *(to - 1);
      --to;
    }
    *to = item;
  }
}

template < typename It >
void __insertion_sort(It first, It last) {
  for (It next = first + 1; __get_pointer(next) < __get_pointer(last); ++next) {
    auto item = rstl::copy_of(*next);
    It to = next;
    while (__get_pointer(to) > __get_pointer(first) && item < *(to - 1)) {
      *to = *(to - 1);
      --to;
    }
    *to = item;
  }
}

template < typename It, typename Cmp >
void sort(It first, It last, const Cmp& cmp) {
  const long count = last - first;
  if (count < 2) {
    return;
  }
  if (count <= 20) {
    rstl::__insertion_sort(first, last, cmp);
    return;
  }

  const It middle = first + count / 2;
  rstl::__sort3(*first, *middle, *(last - 1), cmp);
  auto pivot = rstl::copy_of(*middle);
  It low = first;
  It high = last - 2;
  while (true) {
    do {
      ++low;
    } while (cmp(*low, pivot));
    while (cmp(pivot, *high)) {
      --high;
    }
    if (!(__get_pointer(low) < __get_pointer(high))) {
      break;
    }
    rstl::swap(*low, *high);
    --high;
  }
  rstl::sort(first, low, cmp);
  rstl::sort(low, last, cmp);
}

// By the elements' own operator<.
template < typename It >
void sort(It first, It last) {
  const long count = last - first;
  if (count < 2) {
    return;
  }
  if (count <= 20) {
    rstl::__insertion_sort(first, last);
    return;
  }

  const It middle = first + count / 2;
  rstl::__sort3(*first, *middle, *(last - 1));
  auto pivot = rstl::copy_of(*middle);
  It low = first;
  It high = last - 2;
  while (true) {
    do {
      ++low;
    } while (*low < pivot);
    while (pivot < *high) {
      --high;
    }
    if (!(__get_pointer(low) < __get_pointer(high))) {
      break;
    }
    rstl::swap(*low, *high);
    --high;
  }
  rstl::sort(first, low);
  rstl::sort(low, last);
}

struct random_access_iterator_tag {};

// Puts the last one where the erased one was.
template < typename Container >
const typename Container::iterator erase_unordered(Container& container, typename Container::iterator at,
                                                   random_access_iterator_tag) {
  if (at != container.end()) {
    *at = rstl::move(container.back());
    container.pop_back();
  }
  return at;
}

template < typename Container >
inline typename Container::iterator erase_unordered(Container& container, typename Container::iterator at) {
  return rstl::erase_unordered(container, at, random_access_iterator_tag());
}

template < typename It, typename Predicate >
inline const It find_if(It first, It last, Predicate predicate) {
  for (; first != last; ++first) {
    if (predicate(*first)) {
      break;
    }
  }
  return first;
}

// Moves what stays to the front; returns the new end.
template < typename It, typename Predicate >
inline const It remove_if(const It& first, const It& last, Predicate predicate) {
  It to = rstl::find_if(first, last, predicate);
  if (to != last) {
    It at = to;
    for (++at; at != last; ++at) {
      if (!predicate(*at)) {
        *to = rstl::move(*at);
        ++to;
      }
    }
  }
  return to;
}

// Two sorted lists into one, what is in both only once.
template < typename ItA, typename ItB, typename Out >
inline Out set_union(ItA a, ItA endA, ItB b, ItB endB, Out out) {
  for (; a != endA && b != endB; ++out) {
    if (*a < *b) {
      *out = *a;
      ++a;
    } else if (*b < *a) {
      *out = *b;
      ++b;
    } else {
      *out = *a;
      ++a;
      ++b;
    }
  }
  for (; b != endB; ++b, ++out) {
    *out = *b;
  }
  for (; a != endA; ++a, ++out) {
    *out = *a;
  }
  return out;
}

} // namespace rstl
