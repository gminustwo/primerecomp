#include "Kyoto/Materials/CMaterialMatrix4Data.hpp"

CMaterialMatrix4Data::CMaterialMatrix4Data(EMaterialDataId id, const CMatrix4f& value)
: CMaterialData(id, kMDT_MAT4), mValue(value) {}
