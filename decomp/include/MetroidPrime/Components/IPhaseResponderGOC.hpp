#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "rstl/vector.hpp"
#include "types.h"

namespace NScriptMsg {
struct SOriginator;
} // namespace NScriptMsg

// Can be moved to any point between its start and its end, 0 to 1: by a timer, a counter, another responder...
class IPhaseResponderGOC : public CGameObjectComponent {
public:
  enum EExternallyDriven { kED_No, kED_Yes }; // the values' names are guesses
  typedef rstl::vector< CDataEnumValue, SLdrAllocator > TTags;

  inline IPhaseResponderGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}
  inline ~IPhaseResponderGOC() override {}
  EComponentInterfaceType GetInterfaceType() const override;
  virtual void SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator,
                        const CDataEnumValue& tag, int index, const TTags& tags) = 0;
  virtual void SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven, const CDataEnumValue& tag, int index,
                                   const TTags& tags) = 0;
  virtual void ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) = 0;
};
