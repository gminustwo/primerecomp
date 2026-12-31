#include "Kyoto/Animation/CGraphAnim.hpp"

#include "Kyoto/Animation/CAnim.hpp"
#include "Kyoto/Animation/CAnimCompStreamInst.hpp"
#include "Kyoto/Animation/CAnimParms.hpp"
#include "Kyoto/Animation/CAnimSequenceInst.hpp"
#include "Kyoto/Animation/CAnimTrans.hpp"
#include "Kyoto/Animation/CGraphFade.hpp"
#include "Kyoto/Math/CMath.hpp"

CGraphAnim::CGraphAnim(const CAnim* anim, const CAnimParms& parms, NAnim::EGraphNodeType type,
                       EGraphNodeStructureType structure)
: CGraphNode(type, structure), mAnim(anim), mBlend(1.f) {
  if (parms.mNoFade) {
    SetFlag(kF_NoFade);
  } else {
    ClearFlag(kF_NoFade);
  }
}

CGraphAnim::~CGraphAnim() {}

CGraphNode* CGraphAnim::FadeOut(CChar& chr) {
  if (!HasFlag(kF_NoFade)) {
    const CAnimTransFade* const fade = mAnim->GetFade();
    if (fade == nullptr || fade->GetFadeOut() <= 0.f) {
      return nullptr;
    }
    return CGraphFade::NewFadeOut(fade->GetFadeOut(), this);
  }
  return nullptr;
}

CGraphNode* CGraphAnim::FadeIn(CChar& chr, CGraphFade* fade) {
  if (!HasFlag(kF_NoFade)) {
    const CAnimTransFade* const parms = mAnim->GetFade();
    if (parms != nullptr && !(parms->GetFadeIn() <= 0.f)) {
      if (fade == nullptr) {
        return CGraphFade::New(CGraphFade::kFM_In, parms->GetFadeIn(), this);
      }
      fade->AttachFade(CGraphFade::kFM_In, parms->GetFadeIn(), this);
      return fade;
    }
  }
  return this;
}

bool CGraphAnim::IsAnimOver(const CChar& chr, int animId, float time) const {
  if (animId != -1 && mAnim->GetId() != animId) {
    return true;
  }
  const rstl::optional_object< float > left = GetTimeRemaining(chr, false);
  return left.valid() && *left - CTimeMath::skNativePrecisionIntInv32 - time <= 0.f;
}

bool CGraphAnim::GetAdvanceTimeRemaining(const CChar& chr, CTime32& time, float lead) const {
  const rstl::optional_object< float > remaining = GetTimeRemaining(chr, true);
  if (!remaining.valid()) {
    return false;
  }
  if (time.IsValid()) {
    const float left = CMath::NeonMax(*remaining - lead, 0.f);
    if (time.IsInfinite()) {
      time = CTime32(left);
    } else {
      time.SetTime(CMath::FastMin(time.GetTime(), left));
    }
  }
  return true;
}

bool CGraphAnim::ContinuePlayback(CChar& chr, const CGraphNodePath& path, const CAnimParms& parms) {
  SetLooping(CAnimValues::ELoopFlags(parms.mLoop), CAnimValues::kLF_Loop);
  if (IsAtEnd()) {
    return false;
  }
  for (int i = 1; i < path.GetDepth(); ++i) {
    CGraphNode* const node = path.GetNode(i);
    if (node->GetType() == NAnim::kGNT_Fade) {
      if (!static_cast< CGraphFade* >(node)->ReverseFadeOut()) {
        return false;
      }
      break;
    }
  }
  parms.mResult = this;
  return true;
}

const CPooledName& CGraphAnim::GetAnimName() const { return mAnim->GetName(); }

CGraphNodePath* CGraphAnim::GetAnimPath(int animId, CGraphNodePath& path) const {
  if (mAnim->GetId() != animId) {
    return nullptr;
  }
  path.Push(this);
  return &path;
}

bool CGraphAnim::SetAnimBlend(float blend) {
  mBlend = blend;
  return true;
}

CTime32 CGraphAnim::FindTimeOfUserEvent_Deprecated(const CChar& chr, const CGraphAnim* anim, uint event) {
  switch (anim->GetType()) {
  case NAnim::kGNT_Stream:
    return static_cast< const CAnimCompStreamInst* >(anim)->FindTimeOfUserEvent_Deprecated(chr, event);
  case NAnim::kGNT_Sequence:
    return static_cast< const CAnimSequenceInst* >(anim)->FindTimeOfUserEvent_Deprecated(chr, event);
  default:
    return CTime32::sInvalid;
  }
}

const float CGraphAnim::GetAnimBlendFactor(const CGraphNode* node) {
  return static_cast< const CGraphAnim* >(node)->mBlend;
}
