#pragma once

#include "Kyoto/Materials/MaterialTypes.hpp"
#include "types.h"

class CGraphicsTextureSampler;
class CGraphicsTextureToken;

// One piece of what a material is made of.
class CMaterialData {
public:
  CMaterialData(EMaterialDataId id, EMaterialDataType type);
  virtual ~CMaterialData();
  virtual bool IsReady() const { return true; }

  inline EMaterialDataId GetId() const { return mId; }
  inline EMaterialDataType GetType() const { return mType; }

private:
  EMaterialDataId mId;
  EMaterialDataType mType;
};
CHECK_SIZEOF(CMaterialData, 0x10);

class CMaterialTextureData : public CMaterialData {
public:
  CMaterialTextureData(EMaterialDataId id);
  ~CMaterialTextureData() override;
  virtual const CGraphicsTextureToken* GetTexture() const = 0;
  virtual const CGraphicsTextureSampler* GetTextureSampler() const = 0;
  virtual uint GetTexCoordIndex() const = 0;
};
CHECK_SIZEOF(CMaterialTextureData, 0x10);

// Data that goes to the shader as it is.
class CPODMaterialData : public CMaterialData {
public:
  CPODMaterialData(EMaterialDataId id);
  ~CPODMaterialData() override;
  bool IsReady() const override;
  virtual const void* GetData() const = 0;
  virtual uint GetDataLength() const = 0;
};
CHECK_SIZEOF(CPODMaterialData, 0x10);
