#include "MetroidPrime/CMappableObjectMP1.hpp"

#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/NCollisionRayCast.hpp"
#include "MetroidPrime/CMapWorldInfoMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakAutoMapperMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerResMP1.hpp"

const CObjectId& CMappableObjectMP1::GetMapIcon(COsContext::ELanguage language, EMappableObjectIcon icon) {
  static const int kIcons[13][9] = {
      {7, 4, 1, 9, 10, 11, 12, 13, 14}, {7, 4, 1, 9, 10, 11, 12, 13, 14}, {7, 6, 0, 9, 10, 11, 12, 13, 14},
      {7, 4, 8, 9, 10, 11, 12, 13, 14}, {7, 4, 0, 9, 10, 11, 12, 13, 14}, {2, 4, 0, 9, 10, 11, 12, 13, 14},
      {5, 6, 3, 9, 10, 11, 12, 13, 14}, {7, 4, 1, 9, 10, 11, 12, 13, 14}, {7, 4, 1, 9, 10, 11, 12, 13, 14},
      {7, 4, 1, 9, 10, 11, 12, 13, 14}, {7, 4, 1, 9, 10, 11, 12, 13, 14}, {7, 4, 1, 9, 10, 11, 12, 13, 14},
      {7, 4, 1, 9, 10, 11, 12, 13, 14},
  };
  if (language == COsContext::kLA_Spanish && icon == kMOI_Icon2 && COsContext::GetRegion() == COsContext::kRE_America) {
    return gpTweakPlayerRes->GetMapIcon(1);
  }
  return gpTweakPlayerRes->GetMapIcon(kIcons[language][icon]);
}

inline CTransform4f CMappableObjectMP1::AdjustTransformForType(uint type, const CTransform4f& xf) {
  CTransform4f offset = CTransform4f::skIdentity;
  if (IsDoorType(type)) {
    const float depth = gpTweakAutoMapper->mDoorCenterC * 0.5f;
    switch (type) {
    case kMOT_BlueDoor:
    case kMOT_ShieldDoor:
    case kMOT_IceDoor:
    case kMOT_WaveDoor:
    case kMOT_PlasmaDoor:
      offset = CTransform4f::Translate(CVector3f(depth, gpTweakAutoMapper->mDoorCenterA * 0.5f, 0.f));
      break;
    case kMOT_BigDoor1:
    case kMOT_BigDoor2:
      offset = CTransform4f::Translate(CVector3f(0.f, 0.f, -depth));
      break;
    case kMOT_Door16:
      offset = CTransform4f::Translate(CVector3f(-0.35f, 0.f, 0.f));
      break;
    default:
      offset = CTransform4f::Translate(CVector3f(2.15f, -depth, 0.f));
      break;
    }
  }
  return xf * offset;
}

inline CVector3f CMappableObjectMP1::GetExtent(uint type) {
  if (!IsDoorType(type)) {
    return CVector3f(1.f, 1.f, 1.f);
  }
  const float a = gpTweakAutoMapper->mDoorCenterA;
  const float b = gpTweakAutoMapper->mDoorCenterB;
  const float c = gpTweakAutoMapper->mDoorCenterC;
  switch (type) {
  case kMOT_BlueDoor:
  case kMOT_ShieldDoor:
  case kMOT_IceDoor:
  case kMOT_WaveDoor:
  case kMOT_PlasmaDoor:
    return CVector3f(c, a * 0.6666667f, b * 0.6666667f);
  case kMOT_BigDoor1:
  case kMOT_BigDoor2:
    return CVector3f(b * 2.f, a * 2.f, c);
  case kMOT_Door16:
    return CVector3f(c, 4.f, 4.f);
  default:
    return CVector3f(4.3f, c, 4.3f);
  }
}

inline CVector3f CMappableObjectMP1::GetTouchExtent() const {
  switch (mType) {
  case kMOT_BlueDoor:
  case kMOT_ShieldDoor:
  case kMOT_IceDoor:
  case kMOT_WaveDoor:
  case kMOT_PlasmaDoor:
  case kMOT_Door16:
    return CVector3f(mExtent.GetX(), mExtent.GetY() * 1.2f, mExtent.GetZ() * 1.2f);
  case kMOT_BigDoor1:
  case kMOT_BigDoor2:
    return CVector3f(mExtent.GetX() * 1.2f, mExtent.GetY() * 1.2f, mExtent.GetZ());
  case kMOT_IceDoorCeiling:
  case kMOT_IceDoorFloor:
  case kMOT_WaveDoorCeiling:
  case kMOT_WaveDoorFloor:
  case kMOT_PlasmaDoorCeiling:
  case kMOT_PlasmaDoorFloor:
  case kMOT_IceDoorFloor2:
  case kMOT_WaveDoorFloor2:
  case kMOT_PlasmaDoorFloor2:
    return CVector3f(mExtent.GetX() * 1.2f, mExtent.GetY(), mExtent.GetZ() * 1.2f);
  default:
    return mExtent;
  }
}

inline CMappableObjectMP1::EDrawKind CMappableObjectMP1::DrawKindForType(uint type) {
  if (IsDoorType(type)) {
    return kDK_Door;
  }
  switch (type) {
  case kMOT_DownArrowYellow:
  case kMOT_UpArrowYellow:
  case kMOT_DownArrowGreen:
  case kMOT_UpArrowGreen:
  case kMOT_DownArrowRed:
  case kMOT_UpArrowRed:
  case kMOT_Elevator:
  case kMOT_SaveStation:
  case kMOT_Object36:
  case kMOT_MissileStation:
    return kDK_Icon;
  default:
    return kDK_Other;
  }
}

static inline CColor4f ColorForType(uint type) {
  switch (type) {
  case CMappableObjectMP1::kMOT_BlueDoor:
  case CMappableObjectMP1::kMOT_BigDoor1:
  case CMappableObjectMP1::kMOT_BigDoor2:
  case CMappableObjectMP1::kMOT_Door16:
    return CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->mDoorColors[0]);
  case CMappableObjectMP1::kMOT_ShieldDoor:
    return CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->mDoorColors[1]);
  case CMappableObjectMP1::kMOT_IceDoor:
  case CMappableObjectMP1::kMOT_IceDoorCeiling:
  case CMappableObjectMP1::kMOT_IceDoorFloor:
  case CMappableObjectMP1::kMOT_IceDoorFloor2:
    return CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->mDoorColors[2]);
  case CMappableObjectMP1::kMOT_WaveDoor:
  case CMappableObjectMP1::kMOT_WaveDoorCeiling:
  case CMappableObjectMP1::kMOT_WaveDoorFloor:
  case CMappableObjectMP1::kMOT_WaveDoorFloor2:
    return CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->mDoorColors[3]);
  case CMappableObjectMP1::kMOT_PlasmaDoor:
  case CMappableObjectMP1::kMOT_PlasmaDoorCeiling:
  case CMappableObjectMP1::kMOT_PlasmaDoorFloor:
  case CMappableObjectMP1::kMOT_PlasmaDoorFloor2:
    return CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->mDoorColors[4]);
  default:
    return CColor4f(1.f, 1.f, 1.f, 1.f);
  }
}

CMappableObjectMP1::CMappableObjectMP1(const CUniverseInfoMP1::SMappableObjectInfoMP1& info, const CObjectId& area,
                                       const CTransform4f& areaXf)
: mId(info.mId)
, mType(info.mType)
, mVisibility(info.mVisibility)
, mTransform(AdjustTransformForType(mType, info.mTransform))
, mExtent(GetExtent(mType))
, mScaledTransform(mTransform * CTransform4f::Scale(mExtent))
, mTouchBounds((areaXf * mTransform).AsOrthonormalized(), GetTouchExtent())
, mDrawKind(DrawKindForType(mType))
, mColor(ColorForType(mType))
, mDrawIndex(-1)
, mArea(area)
, xe8_(0)
, xf0_(0) {}

bool CMappableObjectMP1::GetIsVisibleToAutoMapper(bool worldVisible, const CMapWorldInfoMP1& info) const {
  const bool areaVisible = info.IsAreaVisitedOrRhsVisible(mArea);
  switch (mVisibility) {
  case kVM_MapStationOrVisit:
  case kVM_MapStationOrVisit2:
    return areaVisible || worldVisible;
  case kVM_Visit:
    if (IsDoorType(mType)) {
      return info.IsDoorVisited(mId);
    }
    return areaVisible;
  case kVM_Never:
    return false;
  default:
    return true;
  }
}

bool CMappableObjectMP1::TestCollision(const CFixedLengthRay& ray, CVector3f& point, CUnitVector3f& normal,
                                       float& distance) const {
  if (IsDoorType(mType)) {
    return NCollisionRayCast::OBBox(ray, mTouchBounds, point, normal, distance) == NCollisionRayCast::kRR_Hit;
  }
  return false;
}
