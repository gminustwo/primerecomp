#pragma once

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/array.hpp"
#include "types.h"

namespace rstl {

template < typename T, ulong N >
void array< T, N >::FromStream(CInputStream& in, array& out) {
  for (ulong i = 0; i < N; ++i) {
    out[i] = in.Get< T >();
  }
}

template < typename T, ulong N >
void array< T, N >::PutTo(COutputStream& out) const {
  for (const T& item : *this) {
    coutput_stream_helper(item, out);
  }
}

} // namespace rstl
