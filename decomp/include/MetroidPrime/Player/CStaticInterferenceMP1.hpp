#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CStateManager;

struct CStaticInterferenceSourceMP1 { // name after the GameCube game's
  TUniqueId mId;
  float mMagnitude;
  float mTimeLeft;
};
CHECK_SIZEOF(CStaticInterferenceSourceMP1, 0xc);

// What disturbs the visors' picture.
class CStaticInterferenceMP1 {
public:
  CStaticInterferenceMP1(int sourceCount);

  void AddSource(TUniqueId id, float magnitude, float duration);
  void RemoveSource(TUniqueId id);
  float GetTotalInterference() const;
  void Update(CStateManager& mgr, float dt);

private:
  rstl::vector< CStaticInterferenceSourceMP1 > mSources;
};
CHECK_SIZEOF(CStaticInterferenceMP1, 0x10);
