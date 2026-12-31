#include "Kyoto/Materials/CMaterialColorData.hpp"

CMaterialColorData::CMaterialColorData(EMaterialDataId id, const CColor4f& color)
: CMaterialData(id, kMDT_COLR), mColor(color) {}

CMaterialColorData::~CMaterialColorData() {}
