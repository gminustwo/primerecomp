#pragma once

#include "Collision/CIncludeExcludeCollisionFilter.hpp"
#include "Kyoto/CDataEnumBitField.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CAITaskManager.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IAIPostGOC.hpp"
#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCoverPoint.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/intrusive_list_hook.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CAABox;
class CDataEnumBitField;
class CEntityGOC;
struct SLdrAIPostCommonData;

class CCoverPointGOC : public IAIPostGOC {
public:
  COMPONENT_CASTS(CCoverPointGOC);

  CCoverPointGOC(SGOComponentInfo& info);
  ~CCoverPointGOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;
  bool IsReservedBy(TUniqueId id) const override;

  void OnAction_ForceBuddySelect(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  bool IsReserved() const override;

  TUniqueId GetOwnerEntityId() const override;

  bool TryReserve(CStateManager& mgr, const CEntityGOC& entity) override;

  void Release(TUniqueId id) override;

  const SLdrAIPostCommonData& GetCommonData() const override;

  inline ELdrCoverType GetCoverType() const { return Properties< SLdrCoverPoint >().mCoverType; }

  inline bool IsOnlyForFactions() const { return Properties< SLdrCoverPoint >().mOnlyForFactions; }

  inline const CDataEnumBitField& GetFactions() const { return mFactions; }

  inline TUniqueId GetOwner() const { return mOwnerEntityId; }

  inline void UpdateThinkSlot() { mThinkSlot.SetActive(ShouldThink()); }
  void Think(CStateManager& mgr, float dt);
  void SetFunctorsActive(CStateManager& mgr, bool active);
  bool ShouldThink() const;
  void CancelUpdateRequest(CStateManager& mgr);
  void TryUpdateLineOfSight(CStateManager& mgr);
  CVector3f GetCoverSafePosition() const;
  void UpdateLineOfSight(const CStateManager& mgr);
  void GatherRelevantLineOfSightEntities(const CStateManager& mgr,
                                         rstl::growable_reserved_vector< const CEntityGOC*, 32 >& entities,
                                         CAABox& bounds) const;
  bool HasBeenUpdatedRecently() const;
  void NotifyAIInterested();
  bool CanProvideCoverForEntity(const CStateManager& mgr, const CEntityGOC& entity) const;

private:
  TFrameSignal::slot mThinkSlot;
  CDataEnumBitField mFactions; // whose creatures may use it
  TUniqueId mOwnerEntityId;    // the creature that has it
  rstl::growable_reserved_vector< TUniqueId, 32 > mEntitiesInSight;
  CIncludeExcludeCollisionFilter mLineOfSightFilter;
  float mTimeSinceUpdate;
  float mTimeSinceAIInterest;
  rstl::optional_object< CAITaskRequest > mUpdateRequest;

public: // the lists of the objects name it
  rstl::intrusive_list_hook< CCoverPointGOC, 0, true > mLinkCoverPoint;
};
CHECK_SIZEOF(CCoverPointGOC, 0x200);
