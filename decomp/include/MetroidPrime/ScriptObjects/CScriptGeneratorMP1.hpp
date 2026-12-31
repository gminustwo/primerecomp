#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "rstl/pair.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Makes objects at the places of others.
class CScriptGeneratorMP1 : public CEntityMP1 {
public:
  CScriptGeneratorMP1(const CEntityInfoMP1& info, int spawnCount, bool noReuseFollowers, const CVector3f& offset,
                      bool noInheritTransform, float minScale, float maxScale);
  ~CScriptGeneratorMP1() override;

  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

private:
  void FindAllTargetObjects(CStateManager& mgr, rstl::vector< TUniqueId >& targets);
  void BuildGenerationList(CStateManager& mgr, rstl::vector< rstl::pair< TUniqueId, CGuid > >& objects);

  int mSpawnCount;
  bool mNoReuseFollowers : 1;
  bool mNoInheritTransform : 1;
  CVector3f mOffset;
  float mMinScale;
  float mMaxScale;
  ushort mNumLoaded; // new: the objects it has made

  friend struct SScriptGeneratorMP1Layout;
};
struct SScriptGeneratorMP1Layout {
  CHECK_OFFSETOF(CScriptGeneratorMP1, mSpawnCount, 0x1c);
  CHECK_OFFSETOF(CScriptGeneratorMP1, mNumLoaded, 0x38);
};
CHECK_SIZEOF(CScriptGeneratorMP1, 0x40);
