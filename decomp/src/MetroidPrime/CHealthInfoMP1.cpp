#include "MetroidPrime/CHealthInfoMP1.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

// The count of values comes first. mInitialHealth isn't read, nor set.
CHealthInfoMP1::CHealthInfoMP1(CInputStream& in) {
  in.ReadUint32();
  mHealth = in.ReadReal32();
  mKnockbackResistance = in.ReadReal32();
}

void CHealthInfoMP1::PutTo(COutputStream& out) const {
  out.WriteInt32(2);
  out.WriteReal32(mHealth);
  out.WriteReal32(mKnockbackResistance);
}
