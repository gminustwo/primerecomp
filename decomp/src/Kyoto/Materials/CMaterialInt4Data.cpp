#include "Kyoto/Materials/CMaterialInt4Data.hpp"

CMaterialInt4Data::CMaterialInt4Data(EMaterialDataId id, const CVector4i& value)
: CMaterialData(id, kMDT_INT4), mValue(value) {}
