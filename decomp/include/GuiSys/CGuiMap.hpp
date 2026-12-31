#pragma once

#include "Collision/CAABoxCollisionTree.hpp"
#include "GuiSys/NGuiMapFormat.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CInputStream;

namespace NGuiMapFormat {
class CGuiMapResourceData;
}

// The map of a level, as it is in the files.
class CGuiMap {
public:
  struct SAreaMapData {
    SAreaMapData(CInputStream& in);

    CObjectId mAreaAssetId;
    rstl::string mName; // guess
    int mAreaIndex;     // guess
    int mVisibilityMode;
    CTransform4f mTransform;
    CVector3f x60_;
    long mCollisionSize;
    rstl::rc_ptr< CAABoxCollisionTree > mCollision;
  };
  typedef rstl::key_value_vector< CObjectId, SAreaMapData > TAreas;

  CGuiMap(CInputStream& in);
  ~CGuiMap();
  static uint CurrentVersion();
  void CopyRenderResourceData(rstl::single_ptr< NGuiMapFormat::CGuiMapResourceData >& out) const;

  inline const rstl::string& GetName() const { return mName; }
  inline const TAreas& GetAreas() const { return mAreas; }

private:
  rstl::string mName;
  TAreas mAreas;
  rstl::single_ptr< NGuiMapFormat::CGuiMapResourceData > mResourceData;
};
CHECK_SIZEOF(CGuiMap::SAreaMapData, 0x88);
CHECK_SIZEOF(CGuiMap, 0x48);
