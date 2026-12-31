#pragma once

#include "Kyoto/Materials/CMaterialColorData.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/CMaterialIntData.hpp"
#include "Kyoto/Materials/CMaterialTextureRawData.hpp"

// Mixes one mip level of two to four reflection probes.
class CReflectionProbeBlendMaterialInstanceData : public CMaterialInstanceData_MaterialDataInterface {
public:
  CReflectionProbeBlendMaterialInstanceData();
  CReflectionProbeBlendMaterialInstanceData(const CGuid& type, TMaterialFlags flags);
  CReflectionProbeBlendMaterialInstanceData(const CGuid& type, TMaterialFlags flags, CMaterialIntData&& shaderMode,
                                            CMaterialColorData&& blendParams, CMaterialTextureRawData&& texture0,
                                            CMaterialTextureRawData&& texture1);
  CReflectionProbeBlendMaterialInstanceData(const CGuid& type, TMaterialFlags flags, CMaterialIntData&& shaderMode,
                                            CMaterialColorData&& blendParams, CMaterialTextureRawData&& texture0,
                                            CMaterialTextureRawData&& texture1, CMaterialTextureRawData&& texture2);
  CReflectionProbeBlendMaterialInstanceData(const CGuid& type, TMaterialFlags flags, CMaterialIntData&& shaderMode,
                                            CMaterialColorData&& blendParams, CMaterialTextureRawData&& texture0,
                                            CMaterialTextureRawData&& texture1, CMaterialTextureRawData&& texture2,
                                            CMaterialTextureRawData&& texture3);
  CReflectionProbeBlendMaterialInstanceData(CReflectionProbeBlendMaterialInstanceData&& other);
  ~CReflectionProbeBlendMaterialInstanceData() override;
  CReflectionProbeBlendMaterialInstanceData& operator=(CReflectionProbeBlendMaterialInstanceData&& other);

  const CMaterialData* GetMaterialData(EMaterialDataId id, EMaterialDataType type) const override;
  bool IsReady() const override;
  void ClearTextureReferences();

  CMaterialIntData& ShaderModeMtrlData();
  const CMaterialIntData& GetShaderModeMtrlData() const;
  CMaterialColorData& BlendParamsMtrlData(); // how much of each probe
  const CMaterialColorData& GetBlendParamsMtrlData() const;
  CMaterialTextureData& SourceTexture0MtrlData();
  const CMaterialTextureData& GetSourceTexture0MtrlData() const;
  CMaterialTextureData& SourceTexture1MtrlData();
  const CMaterialTextureData& GetSourceTexture1MtrlData() const;
  CMaterialTextureData& SourceTexture2MtrlData();
  const CMaterialTextureData& GetSourceTexture2MtrlData() const;
  CMaterialTextureData& SourceTexture3MtrlData();
  const CMaterialTextureData& GetSourceTexture3MtrlData() const;

private:
  CMaterialIntData mShaderMode;
  CMaterialColorData mBlendParams;
  CMaterialTextureRawData mTexture0;
  CMaterialTextureRawData mTexture1;
  CMaterialTextureRawData mTexture2;
  CMaterialTextureRawData mTexture3;
};
CHECK_SIZEOF(CReflectionProbeBlendMaterialInstanceData, 0x138);
