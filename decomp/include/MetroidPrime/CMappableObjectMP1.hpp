#pragma once

#include "Collision/COBBox.hpp"
#include "Kyoto/Basics/COsContext.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CUniverseInfoMP1.hpp"
#include "types.h"

class CFixedLengthRay;
class CMapWorldInfoMP1;
class CUnitVector3f;

// A door or an icon on the map of a room. Most values' names are the GameCube game's.
class CMappableObjectMP1 {
public:
  enum EMappableObjectType {
    kMOT_BlueDoor,
    kMOT_ShieldDoor,
    kMOT_IceDoor,
    kMOT_WaveDoor,
    kMOT_PlasmaDoor,
    kMOT_BigDoor1,
    kMOT_BigDoor2,
    kMOT_IceDoorCeiling,
    kMOT_IceDoorFloor,
    kMOT_WaveDoorCeiling,
    kMOT_WaveDoorFloor,
    kMOT_PlasmaDoorCeiling,
    kMOT_PlasmaDoorFloor,
    kMOT_IceDoorFloor2,
    kMOT_WaveDoorFloor2,
    kMOT_PlasmaDoorFloor2,
    kMOT_Door16, // not in the GameCube game
    kMOT_DownArrowYellow = 27,
    kMOT_UpArrowYellow,
    kMOT_DownArrowGreen,
    kMOT_UpArrowGreen,
    kMOT_DownArrowRed,
    kMOT_UpArrowRed,
    kMOT_Elevator,
    kMOT_SaveStation,
    kMOT_Object35,
    kMOT_Object36,
    kMOT_MissileStation
  };
  enum EVisMode { kVM_Always, kVM_MapStationOrVisit, kVM_Visit, kVM_Never, kVM_MapStationOrVisit2 };
  enum EDrawKind { kDK_Door, kDK_Icon, kDK_Other }; // guesses
  // By what they are in the table of icons.
  enum EMappableObjectIcon {
    kMOI_Icon0,
    kMOI_Icon1,
    kMOI_Icon2,
    kMOI_Icon3,
    kMOI_Icon4,
    kMOI_Icon5,
    kMOI_Icon6,
    kMOI_Icon7,
    kMOI_Icon8
  };

  static const CObjectId& GetMapIcon(COsContext::ELanguage language, EMappableObjectIcon icon);

  CMappableObjectMP1(const CUniverseInfoMP1::SMappableObjectInfoMP1& info, const CObjectId& area,
                     const CTransform4f& areaXf);
  bool GetIsVisibleToAutoMapper(bool worldVisible, const CMapWorldInfoMP1& info) const;
  bool TestCollision(const CFixedLengthRay& ray, CVector3f& point, CUnitVector3f& normal, float& distance) const;

  static inline bool IsDoorType(uint type) { return type <= kMOT_Door16; }

  inline const CGuid& GetId() const { return mId; }
  inline uint GetType() const { return mType; }
  inline uint GetVisibilityMode() const { return mVisibility; }
  inline const CTransform4f& GetScaledTransform() const { return mScaledTransform; }
  inline EDrawKind GetDrawKind() const { return mDrawKind; }
  inline const CColor4f& GetColor() const { return mColor; }
  inline void SetDrawIndex(int index) { mDrawIndex = index; }
  inline int GetDrawIndex() const { return mDrawIndex; }

private:
  static CTransform4f AdjustTransformForType(uint type, const CTransform4f& xf);
  static CVector3f GetExtent(uint type);
  static EDrawKind DrawKindForType(uint type);
  CVector3f GetTouchExtent() const;

  CGuid mId;
  uint mType;
  uint mVisibility;
  CTransform4f mTransform;
  CVector3f mExtent;
  CTransform4f mScaledTransform;
  COBBox mTouchBounds;
  EDrawKind mDrawKind;
  CColor4f mColor;
  int mDrawIndex; // among those of its kind
  CObjectId mArea;
  ulong xe8_;
  ulong xf0_;
};
CHECK_SIZEOF(CMappableObjectMP1, 0xf8);
