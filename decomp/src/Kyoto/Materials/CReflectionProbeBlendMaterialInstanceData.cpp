#include "Kyoto/Materials/CReflectionProbeBlendMaterialInstanceData.hpp"

#include "Kyoto/CGuid.hpp"
#include "Kyoto/Graphics/CGraphicsTextureSampler.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Math/CColor4f.hpp"

static const EMaterialDataId kNoId = EMaterialDataId(-1);

extern const CGuid skUnknownMaterialId;

CReflectionProbeBlendMaterialInstanceData::CReflectionProbeBlendMaterialInstanceData()
: CMaterialInstanceData_MaterialDataInterface(skUnknownMaterialId, TMaterialFlags())
, mShaderMode(kNoId, 0)
, mBlendParams(kNoId, CColor4f(0.f, 0.f, 0.f, 1.f))
, mTexture0(kNoId, rstl::ncrc_ptr< CGraphicsTextureToken >())
, mTexture1(kNoId, rstl::ncrc_ptr< CGraphicsTextureToken >())
, mTexture2(kNoId, rstl::ncrc_ptr< CGraphicsTextureToken >())
, mTexture3(kNoId, rstl::ncrc_ptr< CGraphicsTextureToken >()) {}

CReflectionProbeBlendMaterialInstanceData::CReflectionProbeBlendMaterialInstanceData(const CGuid& type, TMaterialFlags flags)
: CMaterialInstanceData_MaterialDataInterface(type, flags)
, mShaderMode(kNoId, 0)
, mBlendParams(kNoId, CColor4f(0.f, 0.f, 0.f, 1.f))
, mTexture0(kNoId, rstl::ncrc_ptr< CGraphicsTextureToken >())
, mTexture1(kNoId, rstl::ncrc_ptr< CGraphicsTextureToken >())
, mTexture2(kNoId, rstl::ncrc_ptr< CGraphicsTextureToken >())
, mTexture3(kNoId, rstl::ncrc_ptr< CGraphicsTextureToken >()) {}

CReflectionProbeBlendMaterialInstanceData::CReflectionProbeBlendMaterialInstanceData(
    const CGuid& type, TMaterialFlags flags, CMaterialIntData&& shaderMode, CMaterialColorData&& blendParams,
    CMaterialTextureRawData&& texture0, CMaterialTextureRawData&& texture1)
: CMaterialInstanceData_MaterialDataInterface(type, flags)
, mShaderMode(rstl::move(shaderMode))
, mBlendParams(rstl::move(blendParams))
, mTexture0(rstl::move(texture0))
, mTexture1(rstl::move(texture1))
, mTexture2(kNoId, rstl::ncrc_ptr< CGraphicsTextureToken >())
, mTexture3(kNoId, rstl::ncrc_ptr< CGraphicsTextureToken >()) {
  TMaterialDataMask mask;
  mask.Set(mShaderMode.GetId());
  mask.Set(mBlendParams.GetId());
  mask.Set(mTexture0.GetId());
  mask.Set(mTexture1.GetId());
  mDataMask.Add(mask);
}

CReflectionProbeBlendMaterialInstanceData::CReflectionProbeBlendMaterialInstanceData(
    const CGuid& type, TMaterialFlags flags, CMaterialIntData&& shaderMode, CMaterialColorData&& blendParams,
    CMaterialTextureRawData&& texture0, CMaterialTextureRawData&& texture1, CMaterialTextureRawData&& texture2)
: CMaterialInstanceData_MaterialDataInterface(type, flags)
, mShaderMode(rstl::move(shaderMode))
, mBlendParams(rstl::move(blendParams))
, mTexture0(rstl::move(texture0))
, mTexture1(rstl::move(texture1))
, mTexture2(rstl::move(texture2))
, mTexture3(kNoId, rstl::ncrc_ptr< CGraphicsTextureToken >()) {
  TMaterialDataMask mask;
  mask.Set(mShaderMode.GetId());
  mask.Set(mBlendParams.GetId());
  mask.Set(mTexture0.GetId());
  mask.Set(mTexture1.GetId());
  mask.Set(mTexture2.GetId());
  mDataMask.Add(mask);
}

CReflectionProbeBlendMaterialInstanceData::CReflectionProbeBlendMaterialInstanceData(
    const CGuid& type, TMaterialFlags flags, CMaterialIntData&& shaderMode, CMaterialColorData&& blendParams,
    CMaterialTextureRawData&& texture0, CMaterialTextureRawData&& texture1, CMaterialTextureRawData&& texture2, CMaterialTextureRawData&& texture3)
: CMaterialInstanceData_MaterialDataInterface(type, flags)
, mShaderMode(rstl::move(shaderMode))
, mBlendParams(rstl::move(blendParams))
, mTexture0(rstl::move(texture0))
, mTexture1(rstl::move(texture1))
, mTexture2(rstl::move(texture2))
, mTexture3(rstl::move(texture3)) {
  TMaterialDataMask mask;
  mask.Set(mShaderMode.GetId());
  mask.Set(mBlendParams.GetId());
  mask.Set(mTexture0.GetId());
  mask.Set(mTexture1.GetId());
  mask.Set(mTexture2.GetId());
  mask.Set(mTexture3.GetId());
  mDataMask.Add(mask);
}

CReflectionProbeBlendMaterialInstanceData::CReflectionProbeBlendMaterialInstanceData(CReflectionProbeBlendMaterialInstanceData&& other)
: CMaterialInstanceData_MaterialDataInterface(other)
, mShaderMode(rstl::move(other.mShaderMode))
, mBlendParams(rstl::move(other.mBlendParams))
, mTexture0(rstl::move(other.mTexture0))
, mTexture1(rstl::move(other.mTexture1))
, mTexture2(rstl::move(other.mTexture2))
, mTexture3(rstl::move(other.mTexture3)) {}

CReflectionProbeBlendMaterialInstanceData&
CReflectionProbeBlendMaterialInstanceData::operator=(CReflectionProbeBlendMaterialInstanceData&& other) {
  CMaterialInstanceData_MaterialDataInterface::operator=(other);
  mShaderMode = rstl::move(other.mShaderMode);
  mBlendParams = rstl::move(other.mBlendParams);
  mTexture0 = rstl::move(other.mTexture0);
  mTexture1 = rstl::move(other.mTexture1);
  mTexture2 = rstl::move(other.mTexture2);
  mTexture3 = rstl::move(other.mTexture3);
  return *this;
}

CReflectionProbeBlendMaterialInstanceData::~CReflectionProbeBlendMaterialInstanceData() {}

const CMaterialData* CReflectionProbeBlendMaterialInstanceData::GetMaterialData(EMaterialDataId id,
                                                                                EMaterialDataType type) const {
  if (mShaderMode.GetId() == id && mShaderMode.GetType() == type) {
    return &mShaderMode;
  }
  if (mBlendParams.GetId() == id && mBlendParams.GetType() == type) {
    return &mBlendParams;
  }
  if (mTexture0.GetId() == id && mTexture0.GetType() == type) {
    return &mTexture0;
  }
  if (mTexture1.GetId() == id && mTexture1.GetType() == type) {
    return &mTexture1;
  }
  if (mTexture2.GetId() == id && mTexture2.GetType() == type) {
    return &mTexture2;
  }
  if (mTexture3.GetId() == id && mTexture3.GetType() == type) {
    return &mTexture3;
  }
  return nullptr;
}

bool CReflectionProbeBlendMaterialInstanceData::IsReady() const { return true; }

void CReflectionProbeBlendMaterialInstanceData::ClearTextureReferences() {
  CMaterialTextureRawData* const textures[] = {&mTexture0, &mTexture1, &mTexture2, &mTexture3};
  for (CMaterialTextureRawData* texture : textures) {
    texture->SetTexture(rstl::ncrc_ptr< CGraphicsTextureToken >());
    texture->SetTextureSampler(rstl::rc_ptr< CGraphicsTextureSampler >());
  }
}

CMaterialIntData& CReflectionProbeBlendMaterialInstanceData::ShaderModeMtrlData() { return mShaderMode; }

const CMaterialIntData& CReflectionProbeBlendMaterialInstanceData::GetShaderModeMtrlData() const { return mShaderMode; }

CMaterialColorData& CReflectionProbeBlendMaterialInstanceData::BlendParamsMtrlData() { return mBlendParams; }

const CMaterialColorData& CReflectionProbeBlendMaterialInstanceData::GetBlendParamsMtrlData() const { return mBlendParams; }

CMaterialTextureData& CReflectionProbeBlendMaterialInstanceData::SourceTexture0MtrlData() { return mTexture0; }

const CMaterialTextureData& CReflectionProbeBlendMaterialInstanceData::GetSourceTexture0MtrlData() const { return mTexture0; }

CMaterialTextureData& CReflectionProbeBlendMaterialInstanceData::SourceTexture1MtrlData() { return mTexture1; }

const CMaterialTextureData& CReflectionProbeBlendMaterialInstanceData::GetSourceTexture1MtrlData() const { return mTexture1; }

CMaterialTextureData& CReflectionProbeBlendMaterialInstanceData::SourceTexture2MtrlData() { return mTexture2; }

const CMaterialTextureData& CReflectionProbeBlendMaterialInstanceData::GetSourceTexture2MtrlData() const { return mTexture2; }

CMaterialTextureData& CReflectionProbeBlendMaterialInstanceData::SourceTexture3MtrlData() { return mTexture3; }

const CMaterialTextureData& CReflectionProbeBlendMaterialInstanceData::GetSourceTexture3MtrlData() const { return mTexture3; }
