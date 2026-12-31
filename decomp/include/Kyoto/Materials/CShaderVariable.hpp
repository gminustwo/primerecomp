#pragma once

#include "types.h"

class CGraphicsStorageBufferToken;
class CGraphicsTextureSampler;
class CGraphicsTextureToken;
class CInputStream;
class CMatrix4f;
class COutputStream;
class CVector2f;
class CVector3f;
class CVector4f;
class CVector4i;
enum ECachedGraphicsTransform : int;
namespace NGraphics {
enum EGlobalConstantBuffer {
  kGCB_Transforms, // named after the features that use them
  kGCB_SystemValues,
  kGCB_LightProbes
};
}

// Where a shader keeps one of its variables.
class CShaderVariable {
public:
  enum EType { kT_0, kT_1 };

  CShaderVariable();
  CShaderVariable(EType type, ushort index);
  CShaderVariable(CInputStream& in);

  void PutTo(COutputStream& out) const;

  // The shader may do without a variable.
  inline bool IsValid() const { return mValue != -1; }
  inline uint GetIndex() const { return ushort(mValue) >> 1; }

private:
  short mValue; // the lowest bit is the type
};
CHECK_SIZEOF(CShaderVariable, 0x2);

// Gives a shader's variables their values. The functions' names are from the class that does it for
// the Switch.
class IShaderVariableBinder {
public:
  virtual ~IShaderVariableBinder();
  virtual void BindInt32(const CShaderVariable& var, int value) = 0;
  virtual void BindReal32(const CShaderVariable& var, float value) = 0;
  virtual void BindVector2f(const CShaderVariable& var, const CVector2f& value) = 0;
  virtual void BindVector3f(const CShaderVariable& var, const CVector3f& value) = 0;
  virtual void BindVector4f(const CShaderVariable& var, const CVector4f& value) = 0;
  virtual void BindVector4i(const CShaderVariable& var, const CVector4i& value) = 0;
  virtual void BindTexture(const CShaderVariable& var, const CGraphicsTextureToken& texture) = 0;
  virtual void BindTextureAndSampler(const CShaderVariable& var,
                                     const CGraphicsTextureToken& texture,
                                     const CGraphicsTextureSampler& sampler) = 0;
  virtual void BindTextureBindless(const CShaderVariable& var,
                                   const CGraphicsTextureToken& texture) = 0;
  virtual void BindTextureAndSamplerBindless(const CShaderVariable& var,
                                             const CGraphicsTextureToken& texture,
                                             const CGraphicsTextureSampler& sampler) = 0;
  virtual void BindMutableTexture(const CShaderVariable& var,
                                  const CGraphicsTextureToken& texture) = 0;
  virtual void BindCachedTransform(const CShaderVariable& var,
                                   ECachedGraphicsTransform transform) = 0;
  virtual void BindMatrix4f(const CShaderVariable& var, const CMatrix4f& value) = 0;
  virtual void BindStorageBuffer(const CShaderVariable& var,
                                 const CGraphicsStorageBufferToken& buffer) = 0;
  virtual void BindMem32(const CShaderVariable& var, uint offset, const void* data, uint size) = 0;
  virtual void FlushGlobalConstantBuffer(NGraphics::EGlobalConstantBuffer buffer) = 0;
};
// What the features call it, from before its name was found.
typedef IShaderVariableBinder CShaderVariableBinder;
