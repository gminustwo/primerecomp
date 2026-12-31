#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NTouchableTriggerUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLiquidVolume.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/intrusive_list_hook.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAABox;
class CDamageInfo;
class CDataEnumValue;
class CTouchableTriggerGOC;
class CVector3f;
class ITouchableGOC;

// A liquid: what gets into its trigger is in it.
class CLiquidVolumeGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CLiquidVolumeGOC);

  CLiquidVolumeGOC(SGOComponentInfo& info);
  ~CLiquidVolumeGOC() override; // inline in the game
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  const NTouchableTriggerUtils::EInhabitantType CanTouchObject(const CStateManager& mgr, const ITouchableGOC& other,
                                                         const CDataEnumValue& tag,
                                                         NTouchableTriggerUtils::EInhabitantContext context) const;
  bool ShouldThink() const;
  bool BoundsOverlapWithVolume(const CAABox& box) const;
  bool GetClosestSurfacePoint(const CStateManager& mgr, const CVector3f& position, CVector3f& point,
                              CVector3f& normal) const;
  void InhabitantAdded(CStateManager& mgr, const TUniqueId& id, CTouchableTriggerGOC& trigger) const;
  void InhabitantRemoved(CStateManager& mgr, const TUniqueId& id, CTouchableTriggerGOC& trigger) const;
  void ModifyDamageInfo(CStateManager& mgr, TUniqueId id, CDamageInfo& info) const;


  inline const CTouchableTriggerGOC* GetTrigger() const { return mTrigger; }
  // The game inlines this; the name is a guess.
  inline const SLdrLiquidVolumeData& GetData() const { return Properties< SLdrLiquidVolume >().mLiquidVolumeData; }

private:
  TFrameSignal::slot mThinkSlot;
  CTouchableTriggerGOC* mTrigger;
  rstl::single_ptr< ISlot > mFilterConnection;
  rstl::single_ptr< ISlot > mAddedConnection;
  rstl::single_ptr< ISlot > mRemovedConnection;
  TUniqueId mPhaseRelay; // told how deep the deepest is

public: // the lists of the objects name it
  rstl::intrusive_list_hook< CLiquidVolumeGOC, 0, true > mLinkLiquidVolume;
};
CHECK_SIZEOF(CLiquidVolumeGOC, 0xc0);
