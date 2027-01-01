#include "Kyoto/Materials/CMaterialStorageBufferData.hpp"

CMaterialStorageBufferData::CMaterialStorageBufferData(
    EMaterialDataId id, const rstl::ncrc_ptr< CGraphicsStorageBufferToken >& buffer)
: CMaterialData(id, kMDT_CPLX), mBuffer(buffer) {}

CMaterialStorageBufferData::~CMaterialStorageBufferData() {}
