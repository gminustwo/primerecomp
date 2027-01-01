#include "MetroidPrime/Typedefs/CounterAdapterLogic/ICounterAdapterLogic.hpp"

ICounterAdapterLogic::ICounterAdapterLogic(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

ICounterAdapterLogic::~ICounterAdapterLogic() {}

TYPEDEF_INTERFACE_SOURCE(CounterAdapterLogic)
