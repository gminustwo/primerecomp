#pragma once

#include "Kyoto/Alloc/TPooledThreadAllocator.hpp"
#include "Kyoto/Animation/CAnimFragMem.hpp"
#include "Kyoto/Animation/CAnimSignalEvent.hpp"
#include "Kyoto/Animation/CAudioFxManager.hpp"
#include "Kyoto/Animation/CEventId.hpp"
#include "Kyoto/Animation/CParticleFxManager.hpp"
#include "Kyoto/CObjectId.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CActionData;
class CAnimFragData;
class CAnimFragNode;
class CChar;
class CCharConstruct;
class CEffectSet;

// The part of a CChar for the events of its animations and states. The names of the fields are guesses.
class CEventData {
public:
  typedef rstl::vector< SQueuedEvent, rstl_pool::TPooledThreadAllocator< (IAllocator::ECategory)10 > > TQueue; // guess
  enum EQueue { kQ_Update, kQ_State, kQ_Advance };                                                           // the same

  CEventData(CCharConstruct& construct, const rstl::optional_object< CObjectId >& area);
  ~CEventData();

  static bool InitConstruct(CCharConstruct& construct, bool& has);
  static CEventData* New(CCharConstruct& construct, const rstl::optional_object< CObjectId >& area);
  void InitCharacter(CChar& chr);
  void Reset(CChar& chr);

  void Update(CChar& chr);
  CAnimFragNode* SetupState(CChar& chr);
  void StateTrigger(CChar& chr); // the events of the states that changed

  void AddEvent(const CEventId& id, int anim);
  void AdvanceEventQueue(CChar& chr, TQueue& queue);

  bool AddNotifySignal(const FAnimUserNotify& function, void* data);
  bool AddScriptSignal(const FAnimScriptNotify& function, void* data);

  // The game inlines these; the names are guesses.
  inline CParticleFxManager* ParticleFx() const { return mParticleFx.get(); }
  inline CAudioFxManager* AudioFx() const { return mAudioFx.get(); }
  inline uint GetAnimStateFrags() const { return mAnimStateFrags; }
  inline CAnimFragMem& FragMem() { return mFragMem; }
  inline CAnimSignalEvent& Signals() { return mSignals; }
  inline const CActionData* GetActions() const { return mActions; }
  inline const CEffectSet* GetEffects() const { return mEffects; }
  inline const rstl::optional_object< CObjectId >& GetAreaAssetId() const { return mAreaAssetId; }
  inline void SetAreaAssetId(const CObjectId& id) { mAreaAssetId = id; }
  inline TQueue& Queue(int queue) { return mQueues[queue]; }

private:
  inline void RunQueue(CChar& chr, TQueue& queue);

  TQueue mQueues[3];
  const CActionData* mActions;
  const CEffectSet* mEffects;
  rstl::single_ptr< CParticleFxManager > mParticleFx;
  rstl::single_ptr< CAudioFxManager > mAudioFx;
  CAnimSignalEvent mSignals;
  CAnimFragNode* mStateNode; // sets the states from the animations
  CAnimFragMem mFragMem;
  const uchar* mStateOps;
  CAnimFragData** mStates; // of the last two updates, for the character's state fragments
  CAnimFragData** mPreviousStates;            // in the same block
  signed char mStateFragCount;
  signed char mFirstStateFrag;
  void* xa8_;           // always null
  uint mAnimStateFrags; // bits: the ones the animations have
  uint mStateFrags;     // of all
  rstl::optional_object< CObjectId > mAreaAssetId;
};
CHECK_SIZEOF(CEventData, 0xd0);
