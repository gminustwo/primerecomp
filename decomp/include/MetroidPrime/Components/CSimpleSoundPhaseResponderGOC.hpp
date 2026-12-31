#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IPhaseResponderGOC.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CDataEnumValue;

class CSimpleSoundPhaseResponderGOC : public IPhaseResponderGOC {
public:
  COMPONENT_CASTS(CSimpleSoundPhaseResponderGOC);

  CSimpleSoundPhaseResponderGOC(SGOComponentInfo& info);
  ~CSimpleSoundPhaseResponderGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void TransformChangedCallback(const CEntityGOC& entity);

  void PlaySound(CStateManager& mgr);
  void StopSound(CStateManager& mgr);
  void SetExternallyDriven(CStateManager& mgr, IPhaseResponderGOC::EExternallyDriven driven, const CDataEnumValue& type, int index,
                           const rstl::vector< CDataEnumValue, SLdrAllocator >& types) override;
  void SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator, const CDataEnumValue& type,
                int index, const rstl::vector< CDataEnumValue, SLdrAllocator >& types) override;
  void ResetPhase(CStateManager& mgr, const CDataEnumValue& type,
                  const rstl::vector< CDataEnumValue, SLdrAllocator >& types) override;

private:
  TFrameSignal::slot mThinkSlot;
  TTransformSignal::slot mTransformChangedCallbackSlot;
  TUniqueId mSoundId;
  bool mExternallyDriven;
  bool mPlaying;
  CVector3f mLastTranslation;
};
CHECK_SIZEOF(CSimpleSoundPhaseResponderGOC, 0x100);
