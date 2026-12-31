#pragma once

#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAudioSoundEffect;
class CFormDescriptor;
class CInputStream;
struct SAreaInfoContext;

namespace NGameArea {
struct SMetaData;
}

// What is known of an area or a world before it is loaded. The names of the fields are guesses.
class CAreaInfo {
public:
  typedef rstl::vector< uchar, rstl::tracked_allocator< IAllocator::ECategory(37),
                                                        IAllocator::kHI_None, 8 > >
      TMetaData;
  typedef rstl::growable_reserved_vector< CGuid, 24 > TChildren;
  enum EType { kT_Invalid = -1, kT_Area, kT_World, kT_Hub = 8, kT_Level };

  CAreaInfo();
  CAreaInfo(CInputStream& in);
  // Written out: the lists of them copy, never move.
  CAreaInfo(const CAreaInfo& other) = default;
  CAreaInfo(CAreaInfo&& other) = default;

  bool AddChild(const CGuid& child);
  void SyncWithMetaData();
  void SyncWithMetaData(NGameArea::SMetaData& data);
  void SetFromContext(const SAreaInfoContext& context, NGameArea::SMetaData&& data);

  inline const CGuid& GetId() const { return mId; }
  inline const rstl::string& GetName() const { return mName; }
  inline uint GetX28() const { return x28_; }
  inline EType GetType() const { return mType; }
  inline const CGuid& GetX30() const { return x30_; } // the map of a level
  inline bool IsHubOrLevel() const { return mType == kT_Hub || mType == kT_Level; }
  inline const TMetaData& GetMetaData() const { return mMetaData; }
  inline const CAABox& GetLightProbeBounds() const { return mLightProbeBounds; }
  inline const CObjectId& GetWorldId() const { return mWorldId; }
  inline const TChildren& GetChildren() const { return mChildren; }

private:
  CGuid mId;
  rstl::string mName;
  uint x28_;
  EType mType;
  CGuid x30_;
  CAABox mLightProbeBounds;
  TMetaData mMetaData; // what the game an area comes from keeps about it
  CObjectId mWorldId;  // of an area
  TChildren mChildren;
};
CHECK_SIZEOF(CAreaInfo, 0x220);

// All worlds and their areas.
class CUniverseInfo {
public:
  enum ELoadDirection {};

  CUniverseInfo();
  CUniverseInfo(const CFormDescriptor& form, CInputStream& in);
  ~CUniverseInfo();

  static uint CurrentVersion();
  static uint ResType();
  static rstl::single_ptr< CUniverseInfo > BuildFromToken(TToken< CUniverseInfo >& token);

  // Null when there is none.
  const CAreaInfo* GetAreaInfo(const CGuid& id) const;
  bool GetAreaInfoPlusChildren(const CGuid& id, rstl::vector< CAreaInfo >& out) const; // false when one is missing
  const CAreaInfo* GetParentZone(const CGuid& id) const;
  const CAreaInfo* GetParentHubOrLevel(const CGuid& id) const;

  rstl::u16string GetLocalizedAreaName(const CAreaInfo* info) const;
  // The same for all.
  rstl::optional_object< TCachedToken< CAudioSoundEffect > > GetLoadingSample(const CAreaInfo* info,
                                                                              ELoadDirection direction,
                                                                              uint index) const;
  void SetAreaInfoList(rstl::vector< CAreaInfo >&& infos);

  inline const rstl::vector< CAreaInfo >& GetAreaInfos() const { return mAreaInfos; }
  inline const CObjectId& GetStartArea() const { return mStartArea; }

private:
  rstl::vector< CAreaInfo > mAreaInfos;
  CObjectId mStartArea;
  rstl::optional_object< TCachedToken< CAudioSoundEffect > > mLoadingSample;
};
CHECK_SIZEOF(CUniverseInfo, 0x40);
