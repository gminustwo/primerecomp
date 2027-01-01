#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NGOCIter.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathMovementMagnetizationPoint.hpp"
#include "types.h"

// A place on a path that draws what moves along it.
class CPathMovementMagnetizationPointGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CPathMovementMagnetizationPointGOC);

  CPathMovementMagnetizationPointGOC(SGOComponentInfo& info);
  ~CPathMovementMagnetizationPointGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  NGOCIter::CLinkedComponentRange GetLinkedPathControlRange(const CStateManager& mgr,
                                                            const CValidConnectionPredicate* predicate) const;
  void NotifyWasStoppedAt(const CStateManager& mgr);
  void NotifyWasPassedOver(const CStateManager& mgr);
  void NotifyNoLongerStoppedAt(const CStateManager& mgr);
  inline const SLdrPathMovementMagnetizationPoint& GetProperties() const {
    return Properties< SLdrPathMovementMagnetizationPoint >();
  }
};
CHECK_SIZEOF(CPathMovementMagnetizationPointGOC, 0x40);
