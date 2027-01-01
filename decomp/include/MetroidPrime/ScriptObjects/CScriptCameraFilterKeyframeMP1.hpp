#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraFilterMP1.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

// Lays a filter over the picture while it is incremented. The names are the GameCube game's.
class CScriptCameraFilterKeyframeMP1 : public CEntityMP1 {
public:
  CScriptCameraFilterKeyframeMP1(const CEntityInfoMP1& info, uint type, uint shape, uint filterIdx, uint unknown,
                                 const CColor4f& color, float timeIn, float timeOut, CObjectId texture);
  ~CScriptCameraFilterKeyframeMP1() override;

  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

private:
  NCameraFilterMP1::CCameraFilterPass::EFilterType mType;
  NCameraFilterMP1::CCameraFilterPass::EFilterShape mShape;
  CStateManagerGameLogicMP1::ECameraFilterStage mFilterIdx;
  uint x28_;
  CColor4f mColor;
  float mTimeIn;
  float mTimeOut;
  rstl::optional_object< CToken > mTexture;
  bool mFilterOn : 1; // new, like the rest; guesses
  bool mOnlyInCinematic : 1;
  float mTimeToIn; // until the component's events; below zero for none
  float mTimeToOut;
};
CHECK_SIZEOF(CScriptCameraFilterKeyframeMP1, 0x68);
