#pragma once

#include "Collision/ICollisionFilter.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/Physics/NPhysicsTypes.hpp"
#include "MetroidPrime/CUniqueIdEnumerator.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrAIGeneratorSelector;
struct SLdrIntActionPayload;

// One of the things a CAIGeneratorGOC chooses from: which creatures, where, and how many.
class CAIGeneratorSelectorGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAIGeneratorSelectorGOC);

  static const NScriptMsg::EScriptAction skSA_OnCreatureDead;

  typedef rstl::optional_object< CUniqueIdEnumerator > TLocations; // the name is a guess

  CAIGeneratorSelectorGOC(SGOComponentInfo& info);
  ~CAIGeneratorSelectorGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_SetPresetCountToValue(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_IncrementPresetCount(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DecrementPresetCount(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_OnCreatureDead(CStateManager& mgr, const CScriptMsg& msg);

  void GatherIdsForGenerator(CStateManager& mgr);
  void CreateCollisionProxy(CStateManager& mgr);
  void UpdateCounterId(const CStateManager& mgr);
  int GetNumToGenerate(int most) const;
  void SetPresetCountValue(int value);
  void EnableAndSetLifetimeLimit(int limit);
  void DisableLifetimeLimit();
  void HandleCreatureSpawn(CStateManager& mgr);
  TLocations NextLocationEnumerator(CStateManager& mgr);
  TLocations NextRandomLocationEnumerator(CStateManager& mgr);
  TLocations NextInOrderLocationEnumerator(CStateManager& mgr);
  float SetNormalizedProbabilityRange(float start, float scale);
  void Reset();
  void PreGenerate(const CStateManager& mgr);
  int GetLinkedCounterValue(const CStateManager& mgr) const;

  // The game inlines these; the names are guesses.
  inline bool IsUsedUp() const { return mLimited && mNumGenerated >= mLifetimeLimit; }
  inline bool HasProbability(float number) const { return mHasRange && number >= mRangeStart && number < mRangeEnd; }
  inline const rstl::vector< CGuid >& GetObjects() const { return mObjects; }
  inline const SLdrAIGeneratorSelector& GetProperties() const { return Properties< SLdrAIGeneratorSelector >(); }
  inline int GetNumLocations() const { return mLocations.size(); }
  inline TPhysicsObjectId GetCollisionProxy() const { return mCollisionProxy; }
  inline const rstl::rc_ptr< ICollisionFilter >& GetCollisionFilter() const { return mCollisionFilter; }

private:
  rstl::vector< CGuid > mObjects; // what it makes copies of
  rstl::vector< SConnectionTarget > mLocations;
  TUniqueId mCounter;
  TPhysicsObjectId mCollisionProxy; // has the size of what comes, to see whether there is room for it
  rstl::rc_ptr< ICollisionFilter > mCollisionFilter;
  rstl::vector< SConnectionTarget >::iterator mNextLocation;
  int mNumAlive;
  int mNumGenerated;
  int mPresetCount;
  float mRangeStart; // of the random numbers that choose it
  float mRangeEnd;
  int mCounterValue;
  int mLifetimeLimit;
  bool mHasRange;
  bool mLimited;
};
CHECK_SIZEOF(CAIGeneratorSelectorGOC, 0xc0);
