#pragma once

#include "Kyoto/Graphics/CGraphicsConstantBufferToken.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CMaterialInstance;
class CShader;
namespace NShaderCore {
struct SConstantBuffer;
}

// Variables that several shaders use, filled in once for a material.
class IShaderSharedBufferCache {
public:
  virtual ~IShaderSharedBufferCache();

  // The shader can fill in the buffer, which is in this slot of it. Returns the buffer's handle.
  virtual uint AddControlShader(CShader& shader, const NShaderCore::SConstantBuffer& buffer,
                                uint slot) = 0;
  virtual void RemoveControlShader(CShader& shader) = 0;

  // False when it can't.
  virtual bool BindCacheData(CGraphicsDeviceContext& context, const CMaterialInstance& instance,
                             TMaterialDataMask mask) const = 0;
  virtual bool UnbindCacheData(CGraphicsDeviceContext& context, const CMaterialInstance& instance,
                               TMaterialDataMask mask) const = 0;
  virtual rstl::ncrc_ptr< CGraphicsConstantBufferToken >
  GetCachedBuffer(CGraphicsDeviceContext& context, uint handle) const = 0;
};
