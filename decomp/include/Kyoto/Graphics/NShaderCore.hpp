#pragma once

#include "Kyoto/Materials/MaterialTypes.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// What shader files say of a shader, for every graphics device. The device's own part is elsewhere.
namespace NShaderCore {

// The stages a shader has parts for. The names are from what NVN is told for them.
enum EShader : int { kS_Vertex, kS_Fragment, kS_Geometry, kS_Compute };

// The names are guesses from what their functions look at.
enum EConstantBufferFlags {
  kCBF_GlobalTransforms = 1 << 0,
  kCBF_Shared = 1 << 1,
  kCBF_SharedByAll = 1 << 2, // not only by the shaders of one material
  kCBF_GlobalSystemValues = 1 << 3,
  kCBF_BakedLightProbeData = 1 << 4
};

// A block of variables. It is only aligned to 4, as it lies in the files.
#pragma pack(push, 4)
struct SConstantBuffer {
  SConstantBuffer(uint x0, uint size, uint flags, const TMaterialFlags& materialFlags,
                  const TMaterialDataMask& materialData);
  SConstantBuffer(CInputStream& in);
  void PutTo(COutputStream& out) const;

  uint x0_;
  uint mSize;
  uint mFlags;
  // Which materials it is for.
  TMaterialFlags mMaterialFlags;
  TMaterialDataMask mMaterialData;
};
#pragma pack(pop)
CHECK_SIZEOF(SConstantBuffer, 0x20);

struct SConstantBufferRef {
  SConstantBufferRef(uint x0, uint x4);
  SConstantBufferRef(CInputStream& in);
  void PutTo(COutputStream& out) const;

  uint x0_;
  uint x4_;
};

// One that comes from a cache.
struct SSharedConstantBufferDesc {
  SSharedConstantBufferDesc(uint slot, uint handle);

  uint mSlot;
  uint mHandle; // the cache's
};

struct SUniform {
  SUniform();
  SUniform(CInputStream& in);
  SUniform(ushort x0, ushort x2);
  void PutTo(COutputStream& out) const;

  ushort x0_;
  ushort x2_;
};

struct SShaderBinding {
  SShaderBinding(const char* name);

  const char* mName;
  long x8_;
};

struct SShaderComponents {
  SShaderComponents(const rstl::vector< uchar >& components, uchar x10, uchar x11);
  SShaderComponents(CInputStream& in);
  void PutTo(COutputStream& out) const;

  rstl::vector< uchar > mComponents;
  uchar x10_;
  uchar x11_;
};
CHECK_SIZEOF(SShaderComponents, 0x18);

struct SDataOffsetAndCount {
  void PutTo(COutputStream& out) const;

  uint mOffset;
  uint mCount;
};

struct SPerfData {
  SPerfData();
  SPerfData(CInputStream& in);
  void PutTo(COutputStream& out) const;

  ushort x0_;
  ushort x2_;
  ushort x4_;
};
CHECK_SIZEOF(SPerfData, 0x6);

uint build_constant_buffer_flags_from_name(const rstl::string& name);
bool is_constant_buffer_shared(const SConstantBuffer& buffer);
uint count_shared_constant_buffers(const SConstantBuffer* buffers, uint count);

} // namespace NShaderCore
