#pragma once

#include "rstl/parameter.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

namespace rstl {

template < typename T, ulong N >
class array {
public:
  inline T& operator[](ulong i) { return mData[i]; }
  inline const T& operator[](ulong i) const { return mData[i]; }
  static inline ulong size() { return N; }
  inline T* data() { return mData; }
  inline const T* data() const { return mData; }
  inline T* begin() { return mData; }
  inline T* end() { return mData + N; }
  inline const T* begin() const { return mData; }
  inline const T* end() const { return mData + N; }

  // In rstl/array_stream.hpp.
  static void FromStream(CInputStream& in, array& out);
  void PutTo(COutputStream& out) const;

  void assign(typename value_parameter< T >::type value) {
    for (T& item : *this) {
      item = value;
    }
  }

private:
  T mData[N];
};

} // namespace rstl
