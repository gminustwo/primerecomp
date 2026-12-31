#include "Kyoto/Materials/CMaterialIntData.hpp"

CMaterialIntData::CMaterialIntData(EMaterialDataId id, int value) : CMaterialData(id, kMDT_INT1), mValue(value) {}
