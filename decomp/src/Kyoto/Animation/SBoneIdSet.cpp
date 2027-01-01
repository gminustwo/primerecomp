#include "Kyoto/Animation/SBoneIdSet.hpp"

#include "Kyoto/Animation/CChar.hpp"

SBoneIdSet::SBoneIdSet() : mHash(0), mNode0(0x7fffffff), mNode2(0x7fffffff), mNode3(0x7fffffff) {}

SBoneIdSet::SBoneIdSet(const CStringHashedCase& name)
: mHash(name.GetHash()), mNode0(0x7fffffff), mNode2(0x7fffffff), mNode3(0x7fffffff) {}

bool SBoneIdSet::InitNode(const CChar& chr) {
  int found = 0;
  mNode0 = chr.GetNodeIdByHash(mHash, NAnim::kAS_Unknown0);
  if (mNode0 != -1) {
    ++found;
  }
  mNode2 = chr.GetNodeIdByHash(mHash, NAnim::kAS_Unknown2);
  if (mNode2 != -1) {
    ++found;
  }
  mNode3 = chr.GetNodeIdByHash(mHash, NAnim::kAS_Any);
  if (mNode3 != -1) {
    ++found;
  }
  return found != 0;
}
