#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Particles/CParticleEventOccurrenceData.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CBuildContext;
class CInputStream;

// What starts at which frame of an effect. The names of the members are guesses.
class CParticleEventKeyframeData {
public:
  class CParticleEventInfo {
  public:
    CParticleEventInfo(CBuildContext& ctx, CInputStream& in);
    CParticleEventInfo(CParticleEventInfo&& other);
    ~CParticleEventInfo();

    void LoadToken(CBuildContext& ctx);
    void Compile(CBuildContext& ctx);
    void FinalizeRef(CBuildContext& ctx);
    void ClearCompile();

    inline const CObjectId& GetAssetId() const { return mId; }
    inline uint GetType() const { return mType; }
    inline const CToken& GetToken() const { return *mToken; }
    inline const CParticleEventOccurrenceData& GetOccurrences() const { return mOccurrences; }

  private:
    CObjectId mId;
    uint mType;
    rstl::optional_object< CToken > mToken;
    int mUnused; // read from the file
    CParticleEventOccurrenceData mOccurrences;
  };
  typedef rstl::tracked_allocator< IAllocator::ECategory(15), IAllocator::EHint(0), 8 > TAllocator;
  typedef rstl::vector< CParticleEventInfo, TAllocator > TEvents;

  CParticleEventKeyframeData(CBuildContext& ctx, int firstLoopFrame, CInputStream& in);

  void Compile(CBuildContext& ctx);
  void FinalizeRef(CBuildContext& ctx);
  void ClearCompile();
  // Null: nothing happens at that frame.
  const TEvents* GetParticleEventsAtFrame(int frame, bool& looped) const;

private:
  int mFirstLoopFrame; // the last of the first time
  int mLoopLength;     // 0: it doesn't start again
  rstl::vector< rstl::pair< int, TEvents >, TAllocator > mFrames;
};
CHECK_SIZEOF(CParticleEventKeyframeData::CParticleEventInfo, 0x48);
CHECK_SIZEOF(CParticleEventKeyframeData, 0x18);

// The sounds of an effect.
class CParticleSystemAudioEventsDescription {
public:
  CParticleSystemAudioEventsDescription();
  ~CParticleSystemAudioEventsDescription();

  void Compile(CBuildContext& ctx);
  void FinalizeRef(CBuildContext& ctx);
  void ClearCompile();

  rstl::vector< rstl::single_ptr< CParticleEventKeyframeData > > mEvents;
};
CHECK_SIZEOF(CParticleSystemAudioEventsDescription, 0x10);
