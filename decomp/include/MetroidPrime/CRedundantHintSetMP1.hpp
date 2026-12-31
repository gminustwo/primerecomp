#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class IObj;
class IObjectStore;

// Where a hint sends the player.
class CRedundantHintBeaconMP1 {
public:
  CRedundantHintBeaconMP1(CInputStream& in);

  inline const CObjectId& GetWorldAssetId() const { return mWorldAssetId; }
  inline const CObjectId& GetAreaAssetId() const { return mAreaAssetId; }
  inline uint GetStringId() const { return mStringId; }

private:
  CObjectId mWorldAssetId;
  CObjectId mAreaAssetId;
  uint mStringId;
};
CHECK_SIZEOF(CRedundantHintBeaconMP1, 0x24);

class CRedundantHintMP1 {
public:
  CRedundantHintMP1(CInputStream& in, int version);

  inline const rstl::string& GetName() const { return mName; }
  inline float GetImmediateTime() const { return mImmediateTime; }
  inline float GetNormalTime() const { return mNormalTime; }
  inline uint GetStringId() const { return mStringId; }
  inline float GetTextTime() const { return mTextTime; }
  inline const rstl::vector< CRedundantHintBeaconMP1 >& GetBeacons() const { return mBeacons; }

private:
  rstl::string mName;
  float mImmediateTime;
  float mNormalTime;
  uint mStringId;
  float mTextTime;
  rstl::vector< CRedundantHintBeaconMP1 > mBeacons;
};
CHECK_SIZEOF(CRedundantHintMP1, 0x38);

// The old game's CGameHintInfo.
class CRedundantHintSetMP1 {
public:
  CRedundantHintSetMP1();
  CRedundantHintSetMP1(CInputStream& in);

  static const CRedundantHintSetMP1& EmptyHints();

  inline const rstl::vector< CRedundantHintMP1 >& GetHints() const { return mHints; }

private:
  rstl::vector< CRedundantHintMP1 > mHints;
};
CHECK_SIZEOF(CRedundantHintSetMP1, 0x10);

const CFactoryFnReturn FRedundantHintSetFactoryMP1(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                                   IObjectStore* store);
