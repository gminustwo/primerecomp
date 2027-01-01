#pragma once

#include "MetroidPrime/CPostFXManager.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAutoExposureHintGOC : public CGameObjectComponent {
public:
  // The names are guesses.
  enum { kFV_Always, kFV_InFluid, kFV_OutOfFluid };

  struct SParams {
    inline SParams(float bias, float min, float max, float start, float speed)
    : mBias(bias), mMin(min), mMax(max), mStart(start), mSpeed(speed) {}

    float mBias;
    float mMin;
    float mMax;
    float mStart; // between the two
    float mSpeed;
  };

  COMPONENT_CASTS(CAutoExposureHintGOC);

  CAutoExposureHintGOC(SGOComponentInfo& info);
  ~CAutoExposureHintGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  int GetPriority() const;
  SParams GetParams() const;
  bool GetShouldDisplay() const;
  void RequestOn(CStateManager& mgr);
  void RequestOff(CStateManager& mgr);
  void SetExternallyDisabled(CStateManager& mgr, bool disabled, NPostFXManager::ETransitionType transition);
  void UpdateRegistration(CStateManager& mgr, bool on, NPostFXManager::ETransitionType transition);
  void InsideFluidStateChanged(CStateManager& mgr, const bool inside);

  void OnAction_RequestOn(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RequestOff(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

private:
  rstl::single_ptr< ISlot > mInsideFluidSlot; // the names are guesses
  bool mInsideFluid;
  bool mRequested;
  bool mExternallyDisabled;
};
CHECK_SIZEOF(CAutoExposureHintGOC, 0x80);
