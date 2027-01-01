#pragma once

#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CRedundantHintSetMP1.hpp"
#include "MetroidPrime/CUniverseInfo.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/pair.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGameState;
class CInputStream;

// Everything the game knows about its worlds before they are loaded.
class CUniverseInfoMP1 {
public:
  typedef rstl::pair< CObjectId, uint > TScanInfo; // a scan and its type
  typedef rstl::vector< TScanInfo, rstl::tracked_allocator< IAllocator::ECategory(37),
                                                            IAllocator::kHI_None, 8 > >
      TScanInfos;

  struct SWorldInfoMP1 {
    const char16_t* GetWorldName() const;
    const char16_t* GetAbbreviatedWorldName() const;

    rstl::string mName;            // of the text
    rstl::string mAbbreviatedName; // of the text
    int mAreaCount;
  };

  typedef rstl::pair< CObjectId, SWorldInfoMP1 > TWorldInfo;

  struct SMappableObjectInfoMP1 {
    SMappableObjectInfoMP1(CInputStream& in);

    CGuid mId; // the names are guesses
    uint mType;
    uint mVisibility;
    CTransform4f mTransform;
  };
  typedef rstl::vector< SMappableObjectInfoMP1 > TMappableObjects;

  class CAreaInfoMP1 {
  public:
    CAreaInfoMP1();
    CAreaInfoMP1(CInputStream& in);

    inline const TScanInfos& GetScanInfos() const { return mScanInfos; }
    inline const TMappableObjects& GetMappableObjects() const { return mMappableObjects; }

  private:
    TScanInfos mScanInfos;
    TMappableObjects mMappableObjects;
  };

  CUniverseInfoMP1();
  ~CUniverseInfoMP1();
  void Initialize(const CGameState& state);
  bool CheckLoadComplete();

  bool DoesWorldExist(CObjectId world) const;
  const SWorldInfoMP1& GetWorldInfo(CObjectId world) const;
  const TMappableObjects* GetMappableObjects(CObjectId area) const;
  const CRedundantHintSetMP1& GetRedundantHintSet() const;

  inline const TScanInfos& GetScanInfos() const { return mScanInfos; }
  inline const rstl::reserved_vector< int, 6 >& GetScanCounts() const { return mScanCounts; }

  static CAreaInfoMP1 ReadAreaInfoMP1(const CAreaInfo::TMetaData& data);

private:
  friend struct SUniverseInfoMP1Check;
  typedef rstl::reserved_vector< TWorldInfo, 16 > TWorldInfos;

  rstl::single_ptr< TCachedToken< CRedundantHintSetMP1 > > mRedundantHintSet;
  TWorldInfos mWorldInfos; // in the order of their ids, like the next one
  TScanInfos mScanInfos;
  rstl::reserved_vector< int, 6 > mScanCounts; // by type
  rstl::key_value_vector< CObjectId, TMappableObjects > mMappableObjects; // by area
};
CHECK_SIZEOF(TCachedToken< CRedundantHintSetMP1 >, 0x18);
CHECK_SIZEOF(CUniverseInfoMP1, 0x4e8);

extern CUniverseInfoMP1* gpUniverseInfo;
