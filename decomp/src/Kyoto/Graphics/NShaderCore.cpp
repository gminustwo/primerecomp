#include "Kyoto/Graphics/NShaderCore.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

namespace NShaderCore {

uint build_constant_buffer_flags_from_name(const rstl::string& name) {
  if (name == rstl::string_l("uc_globalTransforms")) {
    return kCBF_GlobalTransforms;
  }
  if (name == rstl::string_l("ub_globalSystemValues")) {
    return kCBF_GlobalSystemValues;
  }
  return name == rstl::string_l("ub_bakedLightProbeData") ? kCBF_BakedLightProbeData : 0;
}

SConstantBuffer::SConstantBuffer(uint x0, uint size, uint flags,
                                 const TMaterialFlags& materialFlags,
                                 const TMaterialDataMask& materialData)
: x0_(x0)
, mSize(size)
, mFlags(flags)
, mMaterialFlags(materialFlags)
, mMaterialData(materialData) {}

SConstantBuffer::SConstantBuffer(CInputStream& in)
: x0_(in.ReadUint32())
, mSize(in.ReadUint32())
, mFlags(in.ReadUint32())
, mMaterialFlags(in.ReadUint32())
, mMaterialData(in) {}

void SConstantBuffer::PutTo(COutputStream& out) const {
  out.WriteUint32(x0_);
  out.WriteUint32(mSize);
  out.WriteUint32(mFlags);
  out.WriteUint32(mMaterialFlags.GetBits());
  mMaterialData.PutTo(out);
}

bool is_constant_buffer_shared(const SConstantBuffer& buffer) {
  return (buffer.mFlags & (kCBF_Shared | kCBF_SharedByAll)) != 0;
}

uint count_shared_constant_buffers(const SConstantBuffer* buffers, uint count) {
  uint shared = 0;
  for (uint i = 0; i < count; ++i) {
    if (is_constant_buffer_shared(buffers[i])) {
      ++shared;
    }
  }
  return shared;
}

SConstantBufferRef::SConstantBufferRef(uint x0, uint x4) : x0_(x0), x4_(x4) {}

SConstantBufferRef::SConstantBufferRef(CInputStream& in)
: x0_(in.ReadUint32()), x4_(in.ReadUint32()) {}

void SConstantBufferRef::PutTo(COutputStream& out) const {
  out.WriteUint32(x0_);
  out.WriteUint32(x4_);
}

SSharedConstantBufferDesc::SSharedConstantBufferDesc(uint slot, uint handle)
: mSlot(slot), mHandle(handle) {}

SUniform::SUniform() : x0_(0), x2_(0) {}

SUniform::SUniform(CInputStream& in) : x0_(in.ReadUint16()), x2_(in.ReadUint16()) {}

SUniform::SUniform(ushort x0, ushort x2) : x0_(x0), x2_(x2) {}

void SUniform::PutTo(COutputStream& out) const {
  out.WriteUint16(x0_);
  out.WriteUint16(x2_);
}

SShaderBinding::SShaderBinding(const char* name) : mName(name), x8_(-1) {}

SShaderComponents::SShaderComponents(const rstl::vector< uchar >& components, uchar x10, uchar x11)
: mComponents(components), x10_(x10), x11_(x11) {}

SShaderComponents::SShaderComponents(CInputStream& in)
: mComponents(in), x10_(in.ReadUint8()), x11_(in.ReadUint8()) {}

void SShaderComponents::PutTo(COutputStream& out) const {
  mComponents.PutTo(out);
  out.WriteUint8(x10_);
  out.WriteUint8(x11_);
}

void SDataOffsetAndCount::PutTo(COutputStream& out) const {
  out.WriteUint32(mOffset);
  out.WriteUint32(mCount);
}

SPerfData::SPerfData() : x0_(0), x2_(0), x4_(0) {}

SPerfData::SPerfData(CInputStream& in)
: x0_(in.ReadUint16()), x2_(in.ReadUint16()), x4_(in.ReadUint16()) {}

void SPerfData::PutTo(COutputStream& out) const {
  out.WriteUint16(x0_);
  out.WriteUint16(x2_);
  out.WriteUint16(x4_);
}

} // namespace NShaderCore
