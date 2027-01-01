#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"

SRenderMaterialTextureOverrideData::SRenderMaterialTextureOverrideData(EMaterialDataId id, const CObjectId& texture,
                                                                       uint texCoordIndex)
: mId(id), mTexture(texture), mTexCoordIndex(texCoordIndex) {}

SRenderMaterialColorOverrideData::SRenderMaterialColorOverrideData(EMaterialDataId id, const CColor4f& color)
: mId(id), mColor(color) {}

IRenderMaterialCustomOverrideData::~IRenderMaterialCustomOverrideData() {}
