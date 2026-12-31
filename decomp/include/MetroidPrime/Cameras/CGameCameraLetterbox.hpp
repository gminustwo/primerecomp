#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "types.h"

class CStateManager;

// Bars at the top and bottom of the screen. The names of the members are guesses.
class CGameCameraLetterbox {
public:
  CGameCameraLetterbox();
  ~CGameCameraLetterbox();

  void Set(CStateManager& mgr, TUniqueId owner, float percent, const CColor4f& color, float time);
  void Update(CStateManager& mgr, float dt);
  void Render();

private:
  void SignalInterpolationFinished(CStateManager& mgr);

  TUniqueId mOwnerId; // is told when the time is over
  float mFrom;        // these heights are of the screen's 2
  float mTo;
  float mHeight;
  CColor4f mColor;
  float mTime;
  float mDuration;
  CRenderJobProxy mRenderJob;
};
CHECK_SIZEOF(CGameCameraLetterbox, 0x38);
