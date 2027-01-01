#pragma once

#include "Kyoto/Math/CColor4f.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CStateManager;
struct SDecalDesc;

// The marks that shots and the like leave in an area; the oldest go for new ones. The names of the fields are guesses.
class CGameAreaDecalManager {
public:
  CGameAreaDecalManager();
  ~CGameAreaDecalManager();

  void Update(CStateManager& mgr, float dt);
  void Shutdown(CStateManager& mgr);
  void AddDecal(CStateManager& mgr, const SDecalDesc& decal, const CColor4f& color, float seconds, float fadeSeconds);

private:
  struct SDecal {
    inline SDecal() : mId(uint(-1)), mColor(0.f, 0.f, 0.f, 1.f), mTime(0.f), mSeconds(3.f), mFadeSeconds(3.f) {}

    uint mId;
    CColor4f mColor;
    float mTime;
    float mSeconds;
    float mFadeSeconds;
  };

  enum { kMaxDecals = 256 };

  rstl::reserved_vector< SDecal, kMaxDecals > mDecals;
  uint mNext;
};
CHECK_SIZEOF(CGameAreaDecalManager, 0x2008);
