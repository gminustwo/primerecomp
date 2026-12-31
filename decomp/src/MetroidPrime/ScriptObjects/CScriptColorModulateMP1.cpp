#include "MetroidPrime/ScriptObjects/CScriptColorModulateMP1.hpp"

#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CUniqueIdEnumerator.hpp"
#include "MetroidPrime/Components/CColorModulateMP1GOC.hpp"
#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrColorModulateMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/algorithm.hpp"

CScriptColorModulateMP1::CScriptColorModulateMP1(const CEntityInfoMP1& info)
: CEntityMP1(info)
, mParent(kInvalidUniqueId)
, mFadeState(kFS_AtoB)
, mCurTime(0.f)
, mColorA(1.f, 1.f, 1.f, 0.f)
, mColorB(1.f, 1.f, 1.f, 0.f)
, mBlendMode(NColorModulateMP1::kBM_Alpha)
, mTimeA2B(0.f)
, mTimeB2A(0.f)
, mDoReverse(false)
, mResetTargetWhenDone(true)
, mDepthCompare(true)
, mDepthUpdate(true)
, mDepthBackwards(false)
, mReversing(false)
, mEnable(false)
, mDieOnEnd(false)
, mIsFadeOutHelper(false)
, mWriteZBufferFirst(false)
, mWriteZBufferFirst2(false)
, xc9_3_(false)
, mUseSplines(false) {}

CScriptColorModulateMP1::CScriptColorModulateMP1(const CEntityInfoMP1& info, const CColor4f& colorA,
                                                 const CColor4f& colorB,
                                                 NColorModulateMP1::EBlendModeMP1 blendMode, float timeA2B,
                                                 float timeB2A, const CMayaSpline& splineA2B,
                                                 const CMayaSpline& splineB2A, bool doReverse,
                                                 bool resetTargetWhenDone, bool depthCompare, bool depthUpdate,
                                                 bool depthBackwards, bool writeZBufferFirst,
                                                 bool writeZBufferFirst2, bool b3, bool startAtOnce, bool useSplines)
: CEntityMP1(info)
, mParent(kInvalidUniqueId)
, mFadeState(kFS_AtoB)
, mCurTime(0.f)
, mColorA(colorA)
, mColorB(colorB)
, mBlendMode(blendMode)
, mTimeA2B(timeA2B)
, mTimeB2A(timeB2A)
, mSplineA2B(splineA2B)
, mSplineB2A(splineB2A)
, mDoReverse(doReverse)
, mResetTargetWhenDone(resetTargetWhenDone)
, mDepthCompare(depthCompare)
, mDepthUpdate(depthUpdate)
, mDepthBackwards(depthBackwards)
, mReversing(false)
, mEnable(false)
, mDieOnEnd(false)
, mIsFadeOutHelper(false)
, mWriteZBufferFirst(writeZBufferFirst)
, mWriteZBufferFirst2(writeZBufferFirst2)
, xc9_3_(b3)
, mStartAtOnce(startAtOnce)
, mUseSplines(useSplines) {
  if (mUseSplines) {
    mTimeA2B = mSplineA2B.GetMaxTime();
    mTimeB2A = mSplineB2A.GetMaxTime();
  }
}

CScriptColorModulateMP1::~CScriptColorModulateMP1() {}

void* CScriptColorModulateMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptColorModulateMP1) {
    return const_cast< CScriptColorModulateMP1* >(this);
  }
  return CEntityMP1::TypesMatch(type);
}

TUniqueId CScriptColorModulateMP1::FadeInHelper(CStateManager& mgr, TUniqueId object, float fadeTime,
                                                bool writeZBufferFirst) {
  const TUniqueId id = NColorModulateMP1::CreateFadeWrapperGOC(
      mgr, object, fadeTime, CColor4f(1.f, 1.f, 1.f, 0.f), CColor4f(1.f, 1.f, 1.f, 1.f), writeZBufferFirst);
  CEntityMP1* entity = GameLogicMP1(mgr).ObjectById(id);
  if (entity == nullptr) {
    return id;
  }
  if (CScriptColorModulateMP1* fade = TCastToPtr< CScriptColorModulateMP1 >(entity)) {
    fade->mParent = object;
    fade->mEnable = true;
    fade->mDieOnEnd = true;
    fade->CacheTargetFlags(mgr);
    fade->Think(0.f, mgr);
  }
  return id;
}

void CScriptColorModulateMP1::CacheTargetFlags(CStateManager& mgr) {
  if (!mResetTargetWhenDone) {
    return;
  }
  const auto& connections = GetConnectionList();
  mTargetFlags.clear();
  mTargetFlags.reserve(connections.size() + 1);
  for (const SConnection& connection : connections) {
    CUniqueIdEnumerator ids = mgr.GetObjectManager().GetUniqueIdListForConnection(connection.mTarget);
    if (ids.RemainingCount() != 0) {
      const TUniqueId id = ids.GetNext();
      if (CEntityMP1* entity = GameLogicMP1(mgr).ObjectById(id)) {
        if (const CActorMP1* actor = TCastToPtr< CActorMP1 >(entity)) {
          mTargetFlags.push_back(rstl::pair< TUniqueId, CModelFlagsMPT >(id, actor->GetModelFlags()));
        }
      }
    }
  }
  if (CEntityMP1* entity = GameLogicMP1(mgr).ObjectById(mParent)) {
    if (const CActorMP1* actor = TCastToPtr< CActorMP1 >(entity)) {
      mTargetFlags.push_back(rstl::pair< TUniqueId, CModelFlagsMPT >(mParent, actor->GetModelFlags()));
    }
  }
}

TUniqueId CScriptColorModulateMP1::FadeOutHelper(CStateManager& mgr, TUniqueId object, float fadeTime,
                                                 bool writeZBufferFirst) {
  const TUniqueId id = NColorModulateMP1::CreateFadeWrapperGOC(
      mgr, object, fadeTime, CColor4f(1.f, 1.f, 1.f, 1.f), CColor4f(1.f, 1.f, 1.f, 0.f), writeZBufferFirst);
  CEntityMP1* entity = GameLogicMP1(mgr).ObjectById(id);
  if (entity == nullptr) {
    return id;
  }
  if (CScriptColorModulateMP1* fade = TCastToPtr< CScriptColorModulateMP1 >(entity)) {
    fade->mParent = object;
    fade->mEnable = true;
    fade->mDieOnEnd = true;
    fade->mIsFadeOutHelper = true;
    fade->CacheTargetFlags(mgr);
    fade->Think(0.f, mgr);
  }
  return id;
}

TUniqueId CScriptColorModulateMP1::FadeInHelper(CStateManager& mgr, TUniqueId object, TUniqueId lastFade,
                                                float fadeTime, bool writeZBufferFirst) {
  NColorModulateMP1::EndEarlyIfNeeded(mgr, lastFade);
  return FadeInHelper(mgr, object, fadeTime, writeZBufferFirst);
}

TUniqueId CScriptColorModulateMP1::FadeOutHelper(CStateManager& mgr, TUniqueId object, TUniqueId lastFade,
                                                 float fadeTime, bool writeZBufferFirst) {
  NColorModulateMP1::EndEarlyIfNeeded(mgr, lastFade);
  return FadeOutHelper(mgr, object, fadeTime, writeZBufferFirst);
}

void CScriptColorModulateMP1::ResetTargetFlags(CStateManager& mgr) {
  for (const rstl::pair< TUniqueId, CModelFlagsMPT >& target : mTargetFlags) {
    if (CActorMP1* actor = TCastToPtr< CActorMP1 >(GameLogicMP1(mgr).ObjectById(target.first))) {
      actor->SetModelFlags(target.second);
    }
  }
}

void CScriptColorModulateMP1::SetTargetFlags(CStateManager& mgr, const CModelFlagsMPT& flags) {
  for (const SConnection& connection : GetConnectionList()) {
    if (!IsMP1Connection(mgr, connection, kSS_Play, kSM_Activate, true)) {
      continue;
    }
    CUniqueIdEnumerator ids = mgr.GetObjectManager().GetUniqueIdListForConnection(connection.mTarget);
    while (ids.HasNext()) {
      if (CActorMP1* actor = TCastToPtr< CActorMP1 >(GameLogicMP1(mgr).ObjectById(ids.GetNext()))) {
        actor->SetModelFlags(flags);
      }
    }
  }
  if (mParent != kInvalidUniqueId) {
    if (CActorMP1* actor = TCastToPtr< CActorMP1 >(GameLogicMP1(mgr).ObjectById(mParent))) {
      actor->SetModelFlags(flags);
    }
  }
}

void CScriptColorModulateMP1::End(CStateManager& mgr) {
  mCurTime = 0.f;
  if (mDoReverse && !mReversing) {
    mReversing = true;
    mFadeState = mFadeState == kFS_AtoB ? kFS_BtoA : kFS_AtoB;
    return;
  }
  mEnable = false;
  mReversing = false;
  if (mResetTargetWhenDone) {
    ResetTargetFlags(mgr);
  }
  if (mIsFadeOutHelper) {
    GameLogicMP1(mgr).DeliverScriptMsg(mParent, GetUniqueId(), kSM_Deactivate);
  }
  SendScriptMsgs(kSS_MaxReached, mgr, kSM_None);
  if (mDieOnEnd) {
    GameLogicMP1(mgr).DeleteObjectRequest(*this);
  }
}

static inline bool IsWhite(const CColor4f& color) {
  return color.GetRed() == 1.f && color.GetGreen() == 1.f && color.GetBlue() == 1.f && color.GetAlpha() == 1.f;
}

CModelFlagsMPT CScriptColorModulateMP1::CalculateFlags(const CColor4f& color) const {
  CModelFlagsMPT flags = CModelFlagsMPT::Normal();
  CModelFlagsMPT::TFlags others;
  switch (mBlendMode) {
  case NColorModulateMP1::kBM_Alpha:
    flags = IsWhite(color) ? CModelFlagsMPT::Normal() : CModelFlagsMPT::AlphaBlended(color);
    break;
  case NColorModulateMP1::kBM_Additive:
    flags = CModelFlagsMPT::Additive(color);
    others.Set(kMF_Unknown14, xc9_3_);
    break;
  case NColorModulateMP1::kBM_Additive2:
    flags = CModelFlagsMPT::AdditiveRGB(color);
    others.Set(kMF_Unknown14, xc9_3_);
    break;
  case NColorModulateMP1::kBM_Opaque:
    flags = IsWhite(color) ? CModelFlagsMPT::Normal() : CModelFlagsMPT::ColorModulate(color);
    break;
  case NColorModulateMP1::kBM_OpaqueAdd:
    flags = CModelFlagsMPT::ColorAdd(color);
    others.Set(kMF_Unknown14, xc9_3_);
    break;
  case NColorModulateMP1::kBM_ColorModulateIncan:
    flags = CModelFlagsMPT::ColorModulateIncan(color);
    others.Set(kMF_Unknown15, xc9_3_);
    break;
  default:
    break;
  }
  if (mWriteZBufferFirst && flags.GetTrans() > 4) {
    others.Set(kMF_WriteZBufferFirst, true);
  }
  others.Set(kMF_WriteZBufferFirst2, mWriteZBufferFirst2);
  others.Set(kMF_DepthBackwards, mDepthBackwards);
  return flags.DepthCompareUpdate(mDepthCompare, mDepthUpdate).WithOtherFlags(others);
}

void CScriptColorModulateMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive() || !mEnable) {
    return;
  }
  mCurTime += dt;
  switch (mFadeState) {
  case kFS_AtoB: {
    CColor4f color(0.f, 0.f, 0.f, 1.f);
    if (mUseSplines) {
      color = CColor4f::Lerp(mColorA, mColorB, mSplineA2B.EvaluateAt(mCurTime, nullptr));
    } else {
      color = CColor4f::Lerp(mColorA, mColorB,
                             close_enough(mTimeA2B, 0.f) ? 1.f : rstl::min_val(mCurTime / mTimeA2B, 1.f));
    }
    SetTargetFlags(mgr, CalculateFlags(color));
    if (mCurTime > mTimeA2B) {
      End(mgr);
    }
    break;
  }
  case kFS_BtoA: {
    CColor4f color(0.f, 0.f, 0.f, 1.f);
    if (mUseSplines) {
      color = CColor4f::Lerp(mColorA, mColorB, mSplineB2A.EvaluateAt(mCurTime, nullptr));
    } else {
      color = CColor4f::Lerp(mColorB, mColorA,
                             close_enough(mTimeB2A, 0.f) ? 1.f : rstl::min_val(mCurTime / mTimeB2A, 1.f));
    }
    SetTargetFlags(mgr, CalculateFlags(color));
    if (mCurTime > mTimeB2A) {
      End(mgr);
    }
    break;
  }
  }
}

void CScriptColorModulateMP1::EndEarly(CStateManager& mgr) {
  switch (mFadeState) {
  case kFS_AtoB:
    SetTargetFlags(mgr, CalculateFlags(CColor4f::Lerp(mColorA, mColorB, 1.f)));
    End(mgr);
    break;
  case kFS_BtoA:
    SetTargetFlags(mgr, CalculateFlags(CColor4f::Lerp(mColorB, mColorA, 1.f)));
    End(mgr);
    break;
  }
}

void CScriptColorModulateMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CEntityMP1::AcceptScriptMsg(msg, sender, mgr);
  if (!GetActive()) {
    return;
  }

  switch (msg) {
  case kSM_Registered:
    if (mStartAtOnce) {
      AcceptScriptMsg(kSM_Increment, GetUniqueId(), mgr);
    }
    break;
  case kSM_InitializedInArea:
    CacheTargetFlags(mgr);
    break;
  case kSM_Increment:
    if (mReversing) {
      mFadeState = mFadeState == kFS_AtoB ? kFS_BtoA : kFS_AtoB;
      mReversing = false;
      break;
    }
    if (mEnable) {
      if (mFadeState == kFS_AtoB) {
        mCurTime = 0.f;
      } else {
        mCurTime = mTimeA2B - mTimeA2B * (mCurTime / mTimeB2A);
      }
    } else {
      SetTargetFlags(mgr, CalculateFlags(mColorA));
    }
    mEnable = true;
    mFadeState = kFS_AtoB;
    break;
  case kSM_Decrement:
    if (mReversing) {
      mFadeState = mFadeState == kFS_AtoB ? kFS_BtoA : kFS_AtoB;
      mReversing = false;
      break;
    }
    if (mEnable) {
      if (mFadeState == kFS_AtoB) {
        mCurTime = 0.f;
      } else {
        mCurTime = mTimeB2A - mTimeB2A * (mCurTime / mTimeA2B);
      }
    } else {
      SetTargetFlags(mgr, CalculateFlags(mColorB));
    }
    mEnable = true;
    mFadeState = kFS_BtoA;
    break;
  default:
    break;
  }
}

TUniqueId NColorModulateMP1::CreateFadeWrapperGOC(CStateManager& mgr, TUniqueId object, float fadeTime,
                                                  const CColor4f& from, const CColor4f& to,
                                                  bool writeZBufferFirst) {
  const CGameObjectComponent* target = mgr.ObjectManager().GetComponentById(object);
  CGameArea* area = target != nullptr && target->EntityGOC() != nullptr ? target->EntityGOC()->GetArea()
                                                                        : mgr.AreaManager()->CurrentArea().get();

  const TUniqueId id = mgr.ObjectManager().AllocateUniqueId();
  NUtilMP1GOC::TConnections connections;
  SScriptLinkList componentLinks;
  SLdrColorModulateMP1* properties = NEW SLdrColorModulateMP1();
  properties->mColorA.mR = from.GetRed();
  properties->mColorA.mG = from.GetGreen();
  properties->mColorA.mB = from.GetBlue();
  properties->mColorA.mA = from.GetAlpha();
  properties->mColorB.mR = to.GetRed();
  properties->mColorB.mG = to.GetGreen();
  properties->mColorB.mB = to.GetBlue();
  properties->mColorB.mA = to.GetAlpha();
  properties->mBlend_Mode = ELdrBlend_Mode_MP1Enum(kBM_Alpha);
  properties->mTimeA2B = fadeTime;
  properties->mTimeB2A = 0.f;
  properties->mDoReverse = false;
  properties->mResetTargetWhenDone = true;
  properties->mDepthCompare = true;
  properties->mDepthUpdate = true;
  properties->mDepthBackwards = false;
  properties->xb1_ = writeZBufferFirst;
  SGOComponentInfo componentInfo(id, kInvalidEditorId, area->GetAssetId(), SGOComponentInfo::kAOC_Yes,
                                 static_cast< NUtilMP1GOC::TConnections&& >(connections),
                                 static_cast< SScriptLinkList&& >(componentLinks),
                                 rstl::auto_ptr< const SGOComponentProperties >(properties));
  CColorModulateMP1GOC* component = NEW CColorModulateMP1GOC(componentInfo);
  mgr.ObjectManager().RegisterComponent(*component);

  SScriptLinkList links;
  NUtilMP1GOC::AddComponentLink(links, component->GetInstanceData().mEditorId, component->GetUniqueId());
  // The game hands over the connections a second time; they are empty.
  SGOComponentInfo info(mgr.ObjectManager().AllocateUniqueId(), kInvalidEditorId, area->GetAssetId(),
                        SGOComponentInfo::kAOC_Yes, static_cast< NUtilMP1GOC::TConnections&& >(connections),
                        static_cast< SScriptLinkList&& >(links), rstl::auto_ptr< const SGOComponentProperties >());
  const CEntityGOC::SGameObjectInfo objectInfo(CTransform4f::skIdentity, CVector3f::skOneVector);
  mgr.ObjectManager().AddAreaEntity(mgr, *area, *NEW CEntityGOC(info, objectInfo), object,
                                    CStateManagerObject::kIART_Yes);
  return id;
}

void NColorModulateMP1::EndEarlyIfNeeded(CStateManager& mgr, TUniqueId fade) {
  if (CEntityMP1* entity = GameLogicMP1(mgr).ObjectById(fade)) {
    if (CScriptColorModulateMP1* modulate = TCastToPtr< CScriptColorModulateMP1 >(entity)) {
      modulate->EndEarly(mgr);
    }
  }
}
