#include "MetroidPrime/TGOCMemFunSignal.hpp"

#include "MetroidPrime/CEntityGOC.hpp"

#include "Kyoto/CDataEnumValue.hpp"

void CGOCSlotHandle::Clear() { Disconnect(); }

// Has the inline one written out here.
__attribute__((used)) static void (CGOCSlotHandle::*const skSetActive)(bool) = &CGOCSlotHandle::SetActive;

// The game has these for every kind of signal.
#define SIGNAL_SOURCE(Signal, ...)                                                                                     \
  template void Signal::Remove(CGOCSlotHandle*);                                                                       \
  template void Signal::SetSlotActive(CGOCSlotHandle*, bool);                                                          \
  template void Signal::SetRequiresSorting(CGOCSlotHandle*);                                                           \
  template Signal::~TGOCMemFunSignal();                                                                                \
  template void Signal::EmitComposed(__VA_ARGS__, const Signal::composer&);

SIGNAL_SOURCE(TTransformSignal, const CEntityGOC&)
SIGNAL_SOURCE(TFrameSignal, CStateManager&, const float)
SIGNAL_SOURCE(TRenderFrameSignal, const CStateManager&, const float)
SIGNAL_SOURCE(TStateSignal, CStateManager&)
SIGNAL_SOURCE(TRenderStateSignal, const CStateManager&)
SIGNAL_SOURCE(TVisibilitySignal, CStateManager&, bool)
SIGNAL_SOURCE(TTouchVisitorSignal, CStateManager&, CSpecialCaseTouchVisitor&)
SIGNAL_SOURCE(TInventorySignal, CStateManager&, const CDataEnumValue&, const float, const float)
