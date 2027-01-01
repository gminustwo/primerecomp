#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLabelActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTransitionActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTutorialActionPayload.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

namespace NUIRelayGOC {
// What a component tells the menus, or the menus a component. Each event uses one of the payloads. The names are
// guesses.
struct SUIProxyEventData {
  inline SUIProxyEventData() : mEvent(kUPE_Invalid), mTransform(CTransform4f(1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f)) {}
  inline explicit SUIProxyEventData(EUIProxyEvent event)
  : mEvent(event), mTransform(CTransform4f(1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f)) {}
  SUIProxyEventData(const SUIProxyEventData& other); // copies only the payload its event uses
  SUIProxyEventData(SUIProxyEventData&& other) = default;

  EUIProxyEvent mEvent;
  rstl::optional_object< CTransform4f > mTransform;
  SLdrLabelActionPayload mLabel;
  SLdrTransitionActionPayload mTransition;
  SLdrTutorialActionPayload mTutorial;
  SLdrDataEnumValueActionPayload mFilter;
};
CHECK_OFFSETOF(SUIProxyEventData, mFilter, 0x88);
CHECK_SIZEOF(SUIProxyEventData, 0x98);
} // namespace NUIRelayGOC
