#pragma once

#include "MetroidPrime/CLiquidVolumeDataWrapper.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/reserved_list.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CLiquidVolumeDataWrapper;
class CDataEnumValue;
class CLiquidVolumeGOC;
class CVector3f;

// Something that can be in a liquid (CLiquidVolumeGOC).
class CLiquidInhabitantGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CLiquidInhabitantGOC);

  CLiquidInhabitantGOC(SGOComponentInfo& info);
  ~CLiquidInhabitantGOC() override; // inline in the game
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  rstl::single_ptr< ISlot > AddInLiquidStateChangeCallback(
      TFunctorR< void, CStateManager&, const CLiquidVolumeDataWrapper&, const bool > callback);

  // The game inlines this; the name is a guess.
  inline bool IsInLiquid() const { return !mVolumes.empty(); }
  rstl::single_ptr< ISlot > AddAllowSurfaceEffectsCallback(TFunctorR< const bool, CStateManager& > callback);
  void EnterLiquidVolume(CStateManager& mgr, const CLiquidVolumeGOC& volume, const SLdrLiquidVolumeData& data);
  void ExitLiquidVolume(CStateManager& mgr, const CLiquidVolumeGOC& volume);
  bool IsCloseToSurface(CStateManager& mgr, const CLiquidVolumeGOC& volume, CVector3f& point, CVector3f& normal) const;
  void GenerateSurfaceEvents(CStateManager& mgr, NScriptMsg::EScriptEvent event, const rstl::string& effect,
                             const CVector3f& point, const CVector3f& normal, const CDataEnumValue& liquidType);
  void GenerateEvents(CStateManager& mgr, NScriptMsg::EScriptEvent event, const NScriptMsg::SOriginator& originator,
                      const CDataEnumValue& liquidType);
  bool IsInDamagingLiquid(const CStateManager& mgr) const;
  bool GetSurfacePoint(const CStateManager& mgr, CVector3f& point) const;
  float GetDepth(const CStateManager& mgr) const;
  const CDataEnumValue& GetLiquidType(const CStateManager& mgr) const;

private:
  typedef rstl::reserved_list< CLiquidVolumeDataWrapper, 10 > TVolumes;

  TVolumes mVolumes; // the newest comes first
  TSignalR< void, CStateManager&, const CLiquidVolumeDataWrapper&, const bool > mInLiquidStateChange;
  TSignalR< const bool, CStateManager& > mAllowSurfaceEffects;
  int mActivatedFrame;
};
CHECK_SIZEOF(CLiquidInhabitantGOC, 0x780);
