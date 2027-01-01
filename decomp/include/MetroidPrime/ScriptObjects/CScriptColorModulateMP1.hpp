#pragma once

#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "rstl/pair.hpp"
#include "rstl/vector.hpp"
#include "types.h"

namespace NColorModulateMP1 {
// The first five are the GameCube game's; the last one's name is its function's.
enum EBlendModeMP1 : int {
  kBM_Alpha,
  kBM_Additive,
  kBM_Additive2,
  kBM_Opaque,
  kBM_OpaqueAdd,
  kBM_ColorModulateIncan
};

TUniqueId CreateFadeWrapperGOC(CStateManager& mgr, TUniqueId object, float fadeTime, const CColor4f& from,
                               const CColor4f& to, bool writeZBufferFirst);
void EndEarlyIfNeeded(CStateManager& mgr, TUniqueId fade);
} // namespace NColorModulateMP1

// Changes the color of others in some time, and back.
class CScriptColorModulateMP1 : public CEntityMP1 {
public:
  enum EFadeState { kFS_AtoB, kFS_BtoA };

  CScriptColorModulateMP1(const CEntityInfoMP1& info);
  CScriptColorModulateMP1(const CEntityInfoMP1& info, const CColor4f& colorA, const CColor4f& colorB,
                          NColorModulateMP1::EBlendModeMP1 blendMode, float timeA2B, float timeB2A,
                          const CMayaSpline& splineA2B, const CMayaSpline& splineB2A, bool doReverse,
                          bool resetTargetWhenDone, bool depthCompare, bool depthUpdate, bool depthBackwards,
                          bool writeZBufferFirst, bool writeZBufferFirst2, bool b3, bool startAtOnce, bool useSplines);
  ~CScriptColorModulateMP1() override;

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

  static TUniqueId FadeInHelper(CStateManager& mgr, TUniqueId object, float fadeTime, bool writeZBufferFirst);
  static TUniqueId FadeOutHelper(CStateManager& mgr, TUniqueId object, float fadeTime, bool writeZBufferFirst);
  // Another fade that hasn't ended yet does at once.
  static TUniqueId FadeInHelper(CStateManager& mgr, TUniqueId object, TUniqueId lastFade, float fadeTime,
                                bool writeZBufferFirst);
  static TUniqueId FadeOutHelper(CStateManager& mgr, TUniqueId object, TUniqueId lastFade, float fadeTime,
                                 bool writeZBufferFirst);

  void EndEarly(CStateManager& mgr);

private:
  void CacheTargetFlags(CStateManager& mgr);
  void ResetTargetFlags(CStateManager& mgr);
  void SetTargetFlags(CStateManager& mgr, const CModelFlagsMPT& flags);
  void End(CStateManager& mgr);
  CModelFlagsMPT CalculateFlags(const CColor4f& color) const;

  TUniqueId mParent;
  EFadeState mFadeState;
  float mCurTime;
  CColor4f mColorA;
  CColor4f mColorB;
  NColorModulateMP1::EBlendModeMP1 mBlendMode;
  float mTimeA2B;
  float mTimeB2A;
  CMayaSpline mSplineA2B; // new
  CMayaSpline mSplineB2A;
  bool mDoReverse : 1;
  bool mResetTargetWhenDone : 1;
  bool mDepthCompare : 1;
  bool mDepthUpdate : 1;
  bool mDepthBackwards : 1;
  bool mReversing : 1;
  bool mEnable : 1;
  bool mDieOnEnd : 1;
  bool mIsFadeOutHelper : 1;
  // New; the names are guesses.
  bool mWriteZBufferFirst : 1; // only when it is blended
  bool mWriteZBufferFirst2 : 1;
  bool xc9_3_ : 1;
  bool mStartAtOnce : 1;
  bool mUseSplines : 1;
  rstl::vector< rstl::pair< TUniqueId, CModelFlagsMPT > > mTargetFlags; // how they were before
};
CHECK_SIZEOF(CScriptColorModulateMP1, 0xe0);
