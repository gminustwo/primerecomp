#include "Kyoto/Materials/CVolumetricFogMaterialData.hpp"

CVolumetricFogMaterialData::CVolumetricFogMaterialData(
    EMaterialDataId id, float param0, float param1, float param2, float param3,
    const rstl::ncrc_ptr< CGraphicsTextureToken >& texture)
: CMaterialData(id, kMDT_CPLX)
, x10_(param0)
, x14_(param1)
, x18_(param2)
, x1c_(param3)
, mTexture(texture) {}
