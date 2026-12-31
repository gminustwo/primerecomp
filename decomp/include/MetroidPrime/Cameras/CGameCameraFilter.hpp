#pragma once

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "types.h"

class CStateManager;
struct SBlendModeState;

namespace NCameraFilter {
// How a filter changes the picture. The names are guesses.
enum EFilterType {
  kFT_None,
  kFT_Add,
  kFT_Max, // the brighter one of the filter and the picture
  kFT_Multiply,
  kFT_Blend,
  kFT_Min, // the darker one; comes and goes at once
};
} // namespace NCameraFilter

// A color or picture over everything, which comes and goes over some time. The names of the members are guesses.
class CGameCameraFilter {
public:
  CGameCameraFilter();
  ~CGameCameraFilter();

  void Set(CStateManager& mgr, TUniqueId owner, NCameraFilter::EFilterType type, const CObjectTag& texture,
           const CColor4f& color, float time);
  void Update(CStateManager& mgr, float dt);
  void Render();

private:
  bool IsInstantType(NCameraFilter::EFilterType type) const;
  void SetInstant(CStateManager& mgr, TUniqueId owner, NCameraFilter::EFilterType type, const CObjectTag& texture,
                  const CColor4f& color);
  void SetFromNoFilter(NCameraFilter::EFilterType type, const CColor4f& color);
  void SetToNoFilter(NCameraFilter::EFilterType type);
  void SignalInterpolationFinished(CStateManager& mgr);
  void RenderColorPassWithBlend(const SBlendModeState& blend);

  NCameraFilter::EFilterType mType;
  NCameraFilter::EFilterType mNextType; // once the time is over
  CColor4f mFrom;
  CColor4f mTo;
  CColor4f mColor;
  float mTime;
  float mDuration;
  TUniqueId mOwnerId; // is told when the time is over
  CObjectTag mTexture;
  CRenderJobProxy mRenderJob;
};
CHECK_SIZEOF(CGameCameraFilter, 0x88);
