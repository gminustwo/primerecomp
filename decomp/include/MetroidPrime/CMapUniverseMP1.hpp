#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;

struct CMapAreaData {
  CMapAreaData(CInputStream& in);

  CTransform4f mTransform;
};

// A world on the map of all worlds. In the GameCube game it was in CMapUniverse.
class CMapWorldData {
public:
  CMapWorldData(CInputStream& in);

  inline const rstl::string& GetWorldLabel() const { return mLabel; }
  inline const CObjectId& GetWorldAssetId() const { return mWorldAssetId; }
  inline const CTransform4f& GetWorldTransform() const { return mTransform; }
  inline const CMapAreaData& GetMapAreaData(int index) const { return mAreaDatas[index]; }
  inline int GetNumMapAreaDatas() const { return mAreaDatas.size(); }
  inline const CColor4f& GetSurfaceColorSelected() const { return mSurfaceColorSelected; }
  inline const CColor4f& GetOutlineColorSelected() const { return mOutlineColorSelected; }
  inline const CColor4f& GetSurfaceColorUnselected() const { return mSurfaceColorUnselected; }
  inline const CColor4f& GetOutlineColorUnselected() const { return mOutlineColorUnselected; }
  inline const CVector3f& GetWorldCenterPoint() const { return mCenterPoint; }
  inline const CAABox& GetBounds() const { return mBounds; }
  inline const rstl::vector< rstl::single_ptr< CTransform4f > >& GetAreaTransforms() const {
    return mAreaTransforms;
  }

private:
  friend struct SMapWorldDataCheck;

  rstl::string mLabel;
  CObjectId mWorldAssetId;
  CTransform4f mTransform;
  rstl::vector< CMapAreaData > mAreaDatas; // the hexagons
  CColor4f mSurfaceColorSelected;
  CColor4f mOutlineColorSelected;
  CColor4f mSurfaceColorUnselected;
  CColor4f mOutlineColorUnselected;
  CVector3f mCenterPoint;
  CAABox mBounds; // guess
  rstl::vector< rstl::single_ptr< CTransform4f > > mAreaTransforms;
};
struct SMapWorldDataCheck {
  CHECK_OFFSETOF(CMapWorldData, mTransform, 0x28);
  CHECK_OFFSETOF(CMapWorldData, mSurfaceColorSelected, 0x68);
  CHECK_OFFSETOF(CMapWorldData, mCenterPoint, 0xa8);
};
CHECK_SIZEOF(CMapWorldData, 0xe0);

// The names are the GameCube game's.
class CMapUniverseDrawParms {
public:
  CMapUniverseDrawParms(float alpha, int focusWorldIndex, CObjectId focusWorldRes, int focusAreaIndex, float flashPulse,
                        const CTransform4f& paneProjectionTransform, const CTransform4f& cameraTransform);

private:
  float mAlpha;
  int mFocusWorldIndex;
  CObjectId mFocusWorldRes;
  int mFocusAreaIndex;
  float mFlashPulse;
  const CTransform4f& mPaneProjectionTransform;
  const CTransform4f& mCameraTransform;
};
CHECK_SIZEOF(CMapUniverseDrawParms, 0x30);

// All worlds.
class CMapUniverseMP1 {
public:
  class CMapObjectSortInfo {
  public:
    CMapObjectSortInfo(float zDistance, int worldIndex, int areaIndex, int objectIndex, CColor4f surfaceColor,
                       CColor4f outlineColor);

  private:
    float mZDistance;
    int mWorldIndex;
    int mAreaIndex;
    int mObjectIndex;
    CColor4f mSurfaceColor;
    CColor4f mOutlineColor;
  };

  CMapUniverseMP1(CInputStream& in);
  ~CMapUniverseMP1();
  static uint CurrentVersion();

  void Draw(const CMapUniverseDrawParms& parms, const CVector3f& pos, float depth1, float depth2) const;
  const CMapWorldData& GetMapWorldDataByWorldAssetId(CObjectId world) const;

  inline const CMapWorldData& GetMapWorldData(int index) const { return mWorldDatas[index]; }
  inline int GetNumMapWorldDatas() const { return mWorldDatas.size(); }
  inline const CVector3f& GetMapUniverseCenterPoint() const { return mUniverseCenter; }
  inline float GetMapUniverseRadius() const { return mUniverseRadius; }

private:
  rstl::vector< CMapWorldData > mWorldDatas;
  CVector3f mUniverseCenter;
  float mUniverseRadius;
};
CHECK_SIZEOF(CMapUniverseMP1, 0x20);
