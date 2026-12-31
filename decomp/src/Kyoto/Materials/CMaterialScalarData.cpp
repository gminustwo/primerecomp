#include "Kyoto/Materials/CMaterialScalarData.hpp"

CMaterialScalarData::CMaterialScalarData(EMaterialDataId id, float value)
: CMaterialData(id, kMDT_SCLR), mValue(value) {}
