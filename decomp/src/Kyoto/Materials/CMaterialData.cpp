#include "Kyoto/Materials/CMaterialData.hpp"

CMaterialTextureData::CMaterialTextureData(EMaterialDataId id) : CMaterialData(id, kMDT_TXTR) {}
CMaterialTextureData::~CMaterialTextureData() {}

CMaterialData::CMaterialData(EMaterialDataId id, EMaterialDataType type) : mId(id), mType(type) {}
CMaterialData::~CMaterialData() {}
