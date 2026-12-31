#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Particles/CParticleGenUpdateJob.hpp"
#include "Kyoto/Threads/CSpinLock.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/single_ptr.hpp"

class CComponentInstance;
class CParticleGen;

// What all particle effects share: there is one of it while anybody holds a reference. The names of the fields are guesses.
class CParticleResource {
public:
  CParticleResource();
  ~CParticleResource();

  static void AddRef();
  static void ReleaseRef();
  static void EnableDuplicateGraveyardEntryDetection(bool enable);
  static void PermanentlyDisableUpdateJobs();
  static bool PopParticleUpdateJobData(CParticleGenUpdateJobData& data);
  static void QueueParticleUpdateJobData(CParticleGen* gen, double dt, const NParticle::TUpdateFlags& flags,
                                         const CParticleGenUpdateJobData::TDoneCallback& done);
  static void ProcessAllParticleUpdateJobs();
  static void UpdateParticleGraveyard();
  static void AddParticleEffectToGraveyard(CParticleGen* gen);
  static void AddParticleSpawnEventInstanceToGraveyard(CComponentInstance* component);

private:
  friend class CParticleResourceRef;

  // A ring that another thread may look into. The names are guesses.
  template < typename T, uint N >
  class TRing {
  public:
    inline TRing() : mWrite(0), mRead(0) {}
    inline ~TRing() {
      while (!empty()) {
        pop_front();
      }
    }
    inline bool empty() const { return mRead == mWrite; }
    inline T& front() { return *reinterpret_cast< T* >(mData + mRead * sizeof(T)); }
    inline void push_back(const T& item) {
      ::new (static_cast< void* >(mData + mWrite * sizeof(T))) T(item);
      mWrite = (mWrite + 1) & (N - 1);
    }
    inline void pop_front() {
      front().~T();
      mRead = (mRead + 1) & (N - 1);
    }

  private:
    alignas(T) char mData[N * sizeof(T)];
    volatile uint mWrite;
    volatile uint mRead;
  };

  template < typename T >
  static inline void AddToGraveyard(rstl::growable_reserved_vector< T*, 1024 >& graveyard, T* object) {
    if (ulong(long(graveyard.size() + 1)) > ulong(long(graveyard.capacity()))) {
      graveyard.reserve(ulong(long(graveyard.capacity())) + 16);
    }
    graveyard.push_back(object);
  }

  static CSpinLock sUsageLock;
  static CParticleResource* sParticleObj;

  int mRefCount;
  rstl::single_ptr< CToken > mCustomTransform;
  void* mRayCastEvalCollisionFilter;
  void (*mDeleteRayCastEvalCollisionFilter)(void* filter);
  bool mUpdateJobsEnabled;
  bool mDuplicateGraveyardEntryDetection; // nothing in the game looks at it
  bool mUpdateJobsPermanentlyDisabled;
  int mUpdateJobs; // those that aren't done
  CSpinLock mGraveyardLock;
  CParticleGenUpdateJob mUpdateJob;
  TRing< CParticleGenUpdateJobData, 1024 > mUpdateJobData;
  rstl::growable_reserved_vector< CParticleGen*, 1024 > mEffectGraveyard;
  rstl::growable_reserved_vector< CComponentInstance*, 1024 > mSpawnEventGraveyard;
};
CHECK_SIZEOF(CParticleResource, 0x120c8);
