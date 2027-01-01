#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "rstl/vector.hpp"
#include "types.h"

namespace NScriptMsg {
struct SOriginator;
} // namespace NScriptMsg

// Is given numbers: by a driver, a relay...
class IRealValueResponderGOC : public CGameObjectComponent {
public:
  enum EExternallyDriven { kED_No, kED_Yes }; // the values' names are guesses
  typedef rstl::vector< CDataEnumValue, SLdrAllocator > TTags;

  inline IRealValueResponderGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}
  inline ~IRealValueResponderGOC() override {}
  EComponentInterfaceType GetInterfaceType() const override;

  virtual void SetRealValue(CStateManager& mgr, float value, const NScriptMsg::SOriginator& originator, int index,
                            const TTags& tags) = 0;
  virtual void SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven, int index, const TTags& tags) = 0;
  virtual void ResetRealValue(CStateManager& mgr, const TTags& tags) = 0;
};
