#include "Kyoto/Animation/CAnimGrid.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CAnimGridInst.hpp"
#include "Kyoto/Animation/CAnimTrans.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Animation/CCoordsNoScale.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Streams/CDataStream.hpp"

CAnimGrid::CAnimGrid(int count, const CAnim::SBaseInfo& info)
: CAnim(info), mAnimCount(count), mParamCount(0), mParams{}, mTransition(nullptr) {} // the game leaves mFade as it is

CAnimGrid::~CAnimGrid() {}

CAnimGrid* CAnimGrid::New(int count, const CAnim::SBaseInfo& info) {
  return ::new (CMemory::Alloc(count * int(sizeof(int)) + int(sizeof(CAnimGrid)), IAllocator::kHI_None,
                               IAllocator::kSC_Default, 8, "NA", "uint8")) CAnimGrid(count, info);
}

CAnimGrid* CAnimGrid::Load(CDataStream& in, const CAnim::SBaseInfo& info) {
  CAnimGrid* const result = New(in.ReadInt32(), info);
  result->ReadIntoMemory(in);
  return result;
}

void CAnimGrid::ReadIntoMemory(CDataStream& in) {
  mGeoInfo.reset(CGridGeoInfo::Load(in));
  mParamCount = in.ReadInt32();
  for (int i = 0; i < mParamCount; ++i) {
    mParams[i] = in.ReadUint32();
  }
  for (int i = 0; i < mAnimCount; ++i) {
    Anims()[i] = in.ReadInt32();
  }
}

CGraphNode* CAnimGrid::Play(CChar& chr, const CAnimParms& parms) const {
  CAnimGridParms own(chr, this, &parms);
  return own.Init();
}

CGraphNode* CAnimGrid::Transition(CChar& chr, const CAnimParms& parms) const { return mTransition->Transition(chr, parms); }

bool CAnimGrid::GetActiveBlend(const CChar& chr, NGridGeo::SBlendSet& blend) const {
  uint values[2];
  return chr.GetPose().GetDwordValueSet(mParamCount, mParams, values) &&
         mGeoInfo->SetupActiveBlend(blend, reinterpret_cast< const float* >(values));
}

float CAnimGrid::GetNativeDuration(const CChar& chr) const {
  const CGridPointData& points = GetPointData();
  const float* const durations = points.GetDurations();
  if (points.HasSameDuration()) {
    return durations[0];
  }
  NGridGeo::SBlendSet blend;
  return GetActiveBlend(chr, blend) ? static_cast< float >(blend.mPoints.Blend(durations)) : -1.f;
}

float CAnimGrid::GetAvgVelocityMag(const CChar& chr) const {
  const CGridPointData& points = GetPointData();
  uint values[2];
  if (points.GetMovementParts() == 0 || !chr.GetPose().GetDwordValueSet(mParamCount, mParams, values)) {
    return 0.f;
  }
  NGridGeo::SBlendSet blend(points.GetMerge());
  mGeoInfo->SetupActiveBlend(blend, reinterpret_cast< const float* >(values));
  float fastest = 0.f;
  const CCharInfo* const info = chr.GetInfo();
  const float* const durations = points.GetDurations();
  for (uint i = 0; i < blend.mPoints.mCount; ++i) {
    // The game takes the first one each time.
    if (const CAnim* const anim = info->GetAnimByIdx(Anims()[points.GetAnim(blend.mPoints.mPoints[0])])) {
      const float speed = anim->GetAvgVelocityMag(chr);
      const float duration = durations[points.HasSameDuration() ? 0 : i];
      fastest = CMath::FastMax(fastest, speed * (anim->GetNativeDuration(chr) / duration));
    }
  }
  return fastest;
}

uchar CAnimGrid::GetAvgMovement(CCoordsNoScale* movement, const CChar& chr) const {
  const CGridPointData& points = GetPointData();
  if (points.GetMovementParts() == 0) {
    return 0;
  }
  const uint count = points.GetCount();
  CCoordsNoScale* const all = static_cast< CCoordsNoScale* >(__builtin_alloca(count * sizeof(CCoordsNoScale)));
  uint parts = 0;
  const CCharInfo* const info = chr.GetInfo();
  for (int i = 0; i < points.GetCount(); ++i) {
    const uchar has = info->GetAnimByIdx(Anims()[points.GetAnim(i)])->GetAvgMovement(&all[i], chr);
    if ((has & 1) == 0) {
      all[i].Rotation() = CQuaternion::sNoRotation;
    }
    if ((has & 4) == 0) {
      all[i].Translation() = CVector3f::skZeroVector;
    }
    parts |= has;
  }
  if (movement != nullptr) {
    *movement = all[0];
    if (count > 1) {
      const float weight = 1.f / static_cast< float >(count);
      float total = weight;
      for (uint i = 1; i < count; ++i) {
        total += weight;
        const float blend = weight * FastReciprocalF(total);
        if ((parts & 1) != 0) {
          movement->Rotation() = CQuaternion::LerpLocal(movement->GetRotation(), all[i].GetRotation(), blend);
        }
        if ((parts & 4) != 0) {
          movement->Translation() = (1.f - blend) * movement->GetTranslation() + blend * all[i].GetTranslation();
        }
      }
    }
  }
  return parts;
}

bool CAnimGrid::SetGridParams(CChar& chr, const CVector2f& parms) const {
  CCharPose* const pose = chr.Pose();
  for (int i = 0; i < mParamCount; ++i) {
    pose->SetDwordValueExt(mParams[i], __builtin_bit_cast(uint, const_cast< CVector2f& >(parms)[i]));
  }
  return true;
}

void CAnimGrid::SetEventStream(const CEventStream* events) {}

const CEventStream* CAnimGrid::GetEventStream() const { return nullptr; }

bool CAnimGrid::GatherActionIds(const CCharInfo& info, rstl::vector< int >& ids) const {
  const int main = GetPointData().GetMainAnim();
  return main >= 0 && info.GetAnimByIdx(Anims()[main])->GatherActionIds(info, ids);
}

const CAnimTransTarget* CAnimGrid::GetTransition() const { return mTransition; }

const CAnimTransFade* CAnimGrid::GetFade() const { return mFade; }

void CAnimGrid::SetTransition(const CAnimTransTarget* transition) { mTransition = transition; }

void CAnimGrid::SetFade(const CAnimTransFade* fade) { mFade = fade; }
