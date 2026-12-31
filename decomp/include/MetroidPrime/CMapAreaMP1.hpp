#pragma once

#include "Collision/CAABoxCollisionTree.hpp"
#include "GuiSys/CGuiMap.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CMappableObjectMP1.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAABox;
class CFixedLengthRay;
class CUnitVector3f;

// The map of a room.
class CMapAreaMP1 {
public:
  enum EVisMode { kVM_Always, kVM_MapStationOrVisit, kVM_Visit, kVM_Never };

  CMapAreaMP1();
  CMapAreaMP1(const CGuiMap::SAreaMapData& data);
  ~CMapAreaMP1();

  bool GetIsVisibleToAutoMapper(bool worldVisible, bool areaVisited) const;
  const CAABox& GetBoundingBox() const;
  bool TestCollision(const CFixedLengthRay& ray, bool objects, CVector3f& point, CUnitVector3f& normal,
                     float& distance) const;

  inline bool HasCollision() const { return mCollision.get() != nullptr; }
  inline const CObjectId& GetAreaAssetId() const { return mAreaAssetId; }
  inline const rstl::string& GetName() const { return mName; }
  inline int GetAreaIndex() const { return mAreaIndex; }
  inline const CTransform4f& GetTransform() const { return mTransform; }
  inline const CVector3f& GetX60() const { return x60_; }
  inline const rstl::vector< CMappableObjectMP1 >& GetMappableObjects() const { return mObjects; }
  inline rstl::vector< CMappableObjectMP1 >& MappableObjects() { return mObjects; }

private:
  CObjectId mAreaAssetId;
  rstl::string mName;
  int mAreaIndex;
  int mVisibilityMode;
  CTransform4f mTransform;
  CVector3f x60_; // the same for the rooms that the minimap shows together
  rstl::rc_ptr< CAABoxCollisionTree > mCollision;
  rstl::vector< CMappableObjectMP1 > mObjects;
};
CHECK_SIZEOF(CMapAreaMP1, 0x90);
