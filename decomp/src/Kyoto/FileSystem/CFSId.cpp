#include "Kyoto/FileSystem/CFSId.hpp"

ulong CFSId::sValueMRU;

CFSId::CFSId(bool generate) : mValue(0) {
  if (generate) {
    mValue = __atomic_add_fetch(&sValueMRU, 1, __ATOMIC_SEQ_CST);
  }
}

bool CFSId::IsValid() const { return mValue != 0; }

bool CFSId::operator==(const CFSId& other) const { return mValue == other.mValue; }

bool CFSId::operator!=(const CFSId& other) const { return mValue != other.mValue; }
