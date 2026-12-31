#pragma once

#include "types.h"

class CGraphicsConstantBufferToken;
class CGraphicsDevice;
class CGraphicsDeviceContext;
class CShader;
class CShaderMaterial;
struct SBuildShaderParams;

// The part of a shader that belongs to the graphics device.
class CShaderCore {
public:
  CShaderCore();
  virtual ~CShaderCore();

  virtual bool BuildShader_AnyThread(CShader& shader, SBuildShaderParams& params) = 0;
  virtual bool BuildShader_GraphicsThread(CGraphicsDevice& device, CShader& shader,
                                          SBuildShaderParams& params) = 0;
  // Fills in one shared buffer of variables.
  virtual bool SetupForCache(CGraphicsDeviceContext& context, const CShader& shader,
                             const CShaderMaterial& material, CGraphicsConstantBufferToken& buffer,
                             uint slot) const = 0;
  virtual bool SetupForInstance(CGraphicsDeviceContext& context, const CShader& shader,
                                const CShaderMaterial& material) const = 0;

  inline int GetId() const { return mId; }

protected:
  int mId;
};
