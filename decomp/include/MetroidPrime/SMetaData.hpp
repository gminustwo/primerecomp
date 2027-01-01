#pragma once

#include "Kyoto/CFourCC.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CEnvironmentVariableManager.hpp"
#include "MetroidPrime/CScriptLoadUnit.hpp"
#include "MetroidPrime/CUniverseInfo.hpp"
#include "MetroidPrime/SGameAreaHeader.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

namespace NGameArea {

// What an area says about one of the parts of its state that are kept. Only the names of the types are the game's.
struct SGameAreaPersistenceStateEnvVar {
  int mValue;
  rstl::string mName;
};
CHECK_SIZEOF(SGameAreaPersistenceStateEnvVar, 0x20);

struct SGameAreaPersistenceState {
  typedef rstl::tracked_allocator< IAllocator::ECategory(37), IAllocator::kHI_None, 8 > TAllocator;

  inline SGameAreaPersistenceState(const CGuid& id, const CGuid& other, const CObjectId& asset, const rstl::string& name)
  : x0_(false), x1_(false), mId(id), x14_(other), mAssetId(asset), mName(name) {}

  bool x0_;
  bool x1_;
  CGuid mId;
  CGuid x14_;
  CObjectId mAssetId;
  rstl::string mName;
  rstl::vector< SGameAreaPersistenceStateEnvVar, TAllocator > mEnvironmentVars;
};
CHECK_SIZEOF(SGameAreaPersistenceState, 0x60);

// What is known of a load unit before the area is loaded. The names of the fields are guesses.
struct SScriptLoadUnitMetaData {
  // The variable that turns it on and off.
  inline const CGuid& GetVariableId() const { return mVariableId != CGuid::skInvalidGuidBase ? mVariableId : mId; }

  CGuid mId;
  CGuid mVariableId; // often invalid: then its own id is meant
  CScriptLoadUnit::TFlags mFlags;
  rstl::ncrc_ptr< rstl::vector< uchar > > mLogic; // whether it is to be loaded; see NScriptLoadUnitUtils
};
CHECK_SIZEOF(SScriptLoadUnitMetaData, 0x38);

struct SCinematic {
  CObjectId mId;
  int x10_;
  rstl::string mName;
};
CHECK_SIZEOF(SCinematic, 0x30);

// What the list of all areas says about one before it is loaded. The names of the fields are guesses.
struct SMetaData {
  typedef rstl::tracked_allocator< IAllocator::ECategory(37), IAllocator::kHI_None, 8 > TAllocator;
  typedef rstl::vector< SGameAreaPersistenceState, TAllocator > TPersistenceStates;
  typedef rstl::vector< SScriptLoadUnitMetaData, TAllocator > TLoadUnits;

  SMetaData();

  ushort mVersion;
  ERoomType mRoomType;
  CFourCC mGameType; // INVL is none
  CObjectId mParentAssetId;
  ushort mMemoryBuckets; // that it needs; 0: as many as there are for its type
  CAABox mBounds;
  bool x38_;
  bool x39_;
  bool x3a_;
  rstl::ncrc_ptr< TPersistenceStates > mPersistenceStates;
  rstl::ncrc_ptr< TLoadUnits > mLoadUnits;
  rstl::vector< CEnvironmentVariableManager::SEnvironmentVar > mEnvironmentVars;
  rstl::vector< SCinematic > mCinematics;
  CAreaInfo::TMetaData mData; // what the game it comes from keeps about it
};
CHECK_SIZEOF(SMetaData, 0x90);
CHECK_OFFSETOF(SMetaData, mBounds, 0x20);
CHECK_OFFSETOF(SMetaData, mEnvironmentVars, 0x60);

} // namespace NGameArea
