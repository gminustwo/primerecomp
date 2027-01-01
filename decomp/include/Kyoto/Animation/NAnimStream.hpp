#pragma once

#include "rstl/vector.hpp"
#include "types.h"

class CDataStream;
class COutputStream;

namespace NAnimStream {

// The names of the fields are guesses.
struct SFragDecode {
  inline SFragDecode(ushort count, ushort id) : mCount(count), mId(id) {}
  static SFragDecode* New(int id, const rstl::vector< ushort >& data);
  static SFragDecode* Load(CDataStream& in);
  void PutTo(COutputStream& out) const;

  ushort mCount;
  ushort mId;
  ushort mData[1]; // as many as there are
};

} // namespace NAnimStream
