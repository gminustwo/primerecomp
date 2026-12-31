#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Particles/CParticleEventOccurrenceData.hpp"
#include "Kyoto/Particles/NEvaluator.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CBuildContext;
class CInputStream;
class CParticleDescription;
class CSpawnSystemComponentDescription;
class IElement;
template < typename T >
class TLockedToken;

namespace NParticle {
enum EKeyframeDataType {};
}

// The names of the members of these classes are guesses.

// An effect that another one starts.
class CSpawnSystemKeyframeInfo {
public:
  CSpawnSystemKeyframeInfo(CBuildContext& ctx, CInputStream& in,
                           const rstl::vector< CSpawnSystemComponentDescription* >& components);
  CSpawnSystemKeyframeInfo(CSpawnSystemKeyframeInfo&& other);
  ~CSpawnSystemKeyframeInfo();

  void InitToken(CBuildContext& ctx, const CParticleDescription& description,
                 const rstl::vector< TLockedToken< CParticleDescription > >& tokens);
  const TLockedToken< CParticleDescription >* GetToken() const;

  inline CParticleEventOccurrenceData& Occurrences() { return mOccurrences; }
  inline const CParticleEventOccurrenceData& Occurrences() const { return mOccurrences; }
  inline const CSpawnSystemComponentDescription* GetComponent() const { return mComponent; } // guess

private:
  CObjectId mId;
  uint mType;                                   // the tag of its resource
  CSpawnSystemComponentDescription* mComponent; // moves it, if there is one
  CParticleEventOccurrenceData mOccurrences;
  const TLockedToken< CParticleDescription >* mToken;
};
CHECK_SIZEOF(CSpawnSystemKeyframeInfo, 0x40);

// Those it starts at a time.
class CSpawnSystemKeyframeEntry {
public:
  typedef rstl::vector< CSpawnSystemKeyframeInfo, rstl::tracked_allocator< IAllocator::ECategory(15),
                                                                           IAllocator::EHint(0), 8 > >
      TInfos;

  CSpawnSystemKeyframeEntry(CBuildContext& ctx, CInputStream& in,
                            const rstl::vector< CSpawnSystemComponentDescription* >& components);
  inline CSpawnSystemKeyframeEntry(CSpawnSystemKeyframeEntry&& other)
  : mFrame(other.mFrame), mInfos(rstl::move(other.mInfos)) {}

  int mFrame;
  TInfos mInfos;
};
CHECK_SIZEOF(CSpawnSystemKeyframeEntry, 0x18);

// A number that is constant or a variable of the system.
struct SIntDataAttribute {
  SIntDataAttribute(CBuildContext& ctx, CInputStream& in);
  inline ~SIntDataAttribute() {
    delete mElement;
    mElement = nullptr;
  }

  int mValue;
  bool mIsConstant;
  NEvaluator::SAddVarAddress mAddress;
  IElement* mElement;
};
CHECK_SIZEOF(SIntDataAttribute, 0x18);

// Which effects another one starts, and when.
class CSpawnSystemKeyframeData {
public:
  typedef rstl::vector< CSpawnSystemKeyframeEntry, rstl::tracked_allocator< IAllocator::ECategory(15),
                                                                            IAllocator::EHint(0), 8 > >
      TEntries;
  typedef void (*FSpawn)(NEvaluator::CVarContext& ctx, const CSpawnSystemKeyframeEntry::TInfos* infos,
                         void* user);

  CSpawnSystemKeyframeData(uint version, NParticle::EKeyframeDataType type, int endFrame,
                           CBuildContext& ctx, CInputStream& in,
                           const rstl::vector< CSpawnSystemComponentDescription* >& components);
  ~CSpawnSystemKeyframeData();

  void InitAllSpawnedSystemTokens(CBuildContext& ctx, const CParticleDescription& description,
                                  const rstl::vector< TLockedToken< CParticleDescription > >& tokens);
  void Update(NEvaluator::CVarContext& ctx, int frame, FSpawn spawn, void* user);
  void UpdateLoopDuration(NEvaluator::CVarContext& ctx, int frame);
  const CSpawnSystemKeyframeEntry::TInfos* GetSpawnedSystemsAtFrame(int frame, int loopDuration,
                                                                    bool& looped) const;
  bool IsLooping() const;
  bool HasSystemsRemaining(int frame) const;
  void FinalizeRef(CBuildContext& ctx);
  void ClearCompile();

private:
  uint mVersion;
  NParticle::EKeyframeDataType mType;
  int mEndFrame;
  int mLoopStart;
  SIntDataAttribute mLoopDuration; // below 1: it doesn't loop
  TEntries mEntries;
};
CHECK_SIZEOF(CSpawnSystemKeyframeData, 0x38);
