#include "MetroidPrime/TGOCBaseSignal.hpp"

template class TGOCSignal2< const CStateManager&, const float >;
template class TGOCBaseSignal< CGOCSlot::callback >;
template void TGOCBaseSignal< CGOCSlot::callback >::EmitInternal(
    TSimpleEmitter2< const CStateManager&, const float, CGOCSlot::callback >&);
