#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

class CActorParametersMP1;
class CElitePirateDataMP1;
class CEntityInfoMP1;
class CModelDataMP1;
class CObjectId;
class CPatternedInfoMP1;
class CTransform4f;

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class COmegaPirateMP1 : public CEntityMP1 {
public:
  COmegaPirateMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
                  const CPatternedInfoMP1& patterned, const CActorParametersMP1& actor, const CElitePirateDataMP1& data,
                  const CObjectId& id420, const CObjectId& skeletonModel,
                  const CObjectId& id440, const CObjectId& id1, const CObjectId& id2,
                  const CObjectId& id3);
  ~COmegaPirateMP1() override;

  // The game inlines this; the name is a guess.
  inline void SetDriverId(TUniqueId id) { mDriverId = id; }

private:
  char x20_[0xfd8];
  TUniqueId mDriverId;
  char xff8_[0x48];
};
CHECK_SIZEOF(COmegaPirateMP1, 0x1040);
