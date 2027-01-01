#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"

#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/algorithm.hpp"

SVertexBufferBindDesc::SVertexBufferBindDesc()
: mBuffer(nullptr), mVertexBuffer(nullptr), mInputMapping(kVIM_None), mOffset(0), mStride(0) {}

SVertexBufferBindDesc::SVertexBufferBindDesc(const CGraphicsBufferToken* buffer,
                                             TVertexInputMappingID inputMapping, uint offset,
                                             uint stride)
: mBuffer(buffer)
, mVertexBuffer(nullptr)
, mInputMapping(inputMapping)
, mOffset(offset)
, mStride(stride) {}

SVertexBufferBindDesc::SVertexBufferBindDesc(const CGraphicsVertexBufferToken* buffer)
: mBuffer(nullptr)
, mVertexBuffer(buffer)
, mInputMapping(buffer != nullptr ? buffer->GetInputMapId() : kVIM_None)
, mOffset(0)
, mStride(buffer != nullptr ? buffer->GetBufferStride(0) : 0) {}

SVertexBufferBindDesc::SVertexBufferBindDesc(const CGraphicsVertexBufferToken* buffer,
                                             TVertexInputMappingID inputMapping, uint offset,
                                             uint stride)
: mBuffer(nullptr)
, mVertexBuffer(buffer)
, mInputMapping(inputMapping)
, mOffset(offset)
, mStride(stride) {}

SVertexDataComponent::SVertexDataComponent()
: mBuffer(uint(-1))
, mOffset(uint(-1))
, mStride(uint(-1))
, mFormat(EVertexDataFormat(-1))
, mComponent(kVC_None)
, mInstanced(false)
, mInstanceStepRate(0) {}

SVertexDataComponent::SVertexDataComponent(uint buffer, uint offset, uint stride,
                                           EVertexDataFormat format, EVertexComponent component)
: mBuffer(buffer)
, mOffset(offset)
, mStride(stride)
, mFormat(format)
, mComponent(component)
, mInstanced(false)
, mInstanceStepRate(0) {}

SVertexDataComponent::SVertexDataComponent(CInputStream& in)
: mBuffer(in.ReadUint32())
, mOffset(in.ReadUint32())
, mStride(in.ReadUint32())
, mFormat(EVertexDataFormat(in.ReadInt32()))
, mComponent(EVertexComponent(in.ReadInt32()))
, mInstanced(false)
, mInstanceStepRate(0) {}

void SVertexDataComponent::PutTo(COutputStream& out) const {
  out.WriteUint32(mBuffer);
  out.WriteUint32(mOffset);
  out.WriteUint32(mStride);
  out.WriteInt32(mFormat);
  out.WriteInt32(mComponent);
}

const bool compare_vertex_data_components(const SVertexDataComponent& a,
                                          const SVertexDataComponent& b) {
  return a.mBuffer == b.mBuffer ? a.mComponent < b.mComponent : a.mBuffer < b.mBuffer;
}

bool components_follow_interleaving_rule(const SVertexDataComponent* components, uint count) {
  for (uint i = 1; i < count; ++i) {
    if (compare_vertex_data_components(components[i], components[i - 1])) {
      return false;
    }
  }
  uint buffer = uint(-1);
  uint stride = 0;
  for (uint i = 0; i != count; ++i) {
    if (components[i].mBuffer == buffer && components[i].mStride != stride) {
      return false;
    }
    buffer = components[i].mBuffer;
    stride = components[i].mStride;
  }
  return true;
}

struct SVertexDataFormatInfo {
  EVertexDataFormat mFormat;
  uint mByteSize;
};
static const SVertexDataFormatInfo skVertexDataFormats[] = {
    {kVDF_0, 1}, {kVDF_1, 1}, {kVDF_2, 1}, {kVDF_3, 1}, {kVDF_4, 2}, {kVDF_5, 2}, {kVDF_6, 2},
    {kVDF_7, 2}, {kVDF_8, 2}, {kVDF_9, 2}, {kVDF_10, 2}, {kVDF_11, 2}, {kVDF_12, 2}, {kVDF_13, 4},
    {kVDF_14, 4}, {kVDF_15, 4}, {kVDF_16, 4}, {kVDF_17, 4}, {kVDF_18, 4}, {kVDF_19, 4},
    {kVDF_20, 4}, {kVDF_Unorm8x4, 4}, {kVDF_22, 4}, {kVDF_23, 4}, {kVDF_24, 4}, {kVDF_25, 4},
    {kVDF_26, 4}, {kVDF_27, 8}, {kVDF_28, 8}, {kVDF_Float2, 8}, {kVDF_30, 8}, {kVDF_31, 8},
    {kVDF_32, 8}, {kVDF_33, 8}, {kVDF_34, 8}, {kVDF_35, 12}, {kVDF_36, 12}, {kVDF_Float3, 12},
    {kVDF_38, 16}, {kVDF_39, 16}, {kVDF_Float4, 16},
};

uint get_vertex_data_format_byte_size(EVertexDataFormat format) {
  return skVertexDataFormats[format].mByteSize;
}

SVertexDataBuffer::SVertexDataBuffer(uint stride, EBufferType type,
                                     const rstl::auto_ptr< uchar >& data, uint size)
: x0_(stride), mType(type), mData(data), mSize(size) {}

SBuildVertexBufferParams::SBuildVertexBufferParams() : mVertexCount(0), x24_(0) {}

void SBuildVertexBufferParams::TakeOrAppendComponents(TVertexDataComponents&& components) {
  if (mComponents.empty()) {
    mComponents = rstl::move(components);
  } else {
    mComponents.insert_into(mComponents.end(), ulong(components.end() - components.begin()),
                            components.begin());
  }
}

CGraphicsVertexComponentCollector::CGraphicsVertexComponentCollector(uint count) : mOffsets(4, 0) {
  mComponents.reserve(count);
}

void CGraphicsVertexComponentCollector::ReserveComponents(uint count) {
  mComponents.reserve(count);
}

void CGraphicsVertexComponentCollector::Add(EVertexComponent component, EVertexDataFormat format) {
  Add(0, component, format);
}

void CGraphicsVertexComponentCollector::Add(uint buffer, EVertexComponent component,
                                            EVertexDataFormat format) {
  uint& offset = mOffsets.data()[buffer];
  mComponents.push_back(SVertexDataComponent(buffer, offset, 0, format, component));
  offset += get_vertex_data_format_byte_size(format);
}

void CGraphicsVertexComponentCollector::MarkInstanced(uint stepRate) {
  for (SVertexDataComponent& component : mComponents) {
    component.mInstanced = true;
    component.mInstanceStepRate = stepRate;
  }
}

SVertexDataComponent*
CGraphicsVertexComponentCollector::ComponentByType(EVertexComponent component) {
  for (SVertexDataComponent& candidate : mComponents) {
    if (candidate.mComponent == component) {
      return &candidate;
    }
  }
  return nullptr;
}

TVertexInputMappingID CGraphicsVertexComponentCollector::ComputeVertexInputMappingID() const {
  return CGraphicsServerDevice::GetVertexInputMappingID(mComponents.data(),
                                                        uint(mComponents.size()));
}

void CGraphicsVertexComponentCollector::Finalize() {
  rstl::sort(mComponents.begin(), mComponents.end(), compare_vertex_data_components);
  for (int i = 0; i < mComponents.size(); ++i) {
    SVertexDataComponent& component = mComponents[ulong(long(i))];
    component.mStride = mOffsets.data()[component.mBuffer];
  }
}

uint CGraphicsVertexComponentCollector::GetOffset(uint buffer) const {
  return mOffsets.data()[buffer];
}

CGraphicsVertexBufferToken::CGraphicsVertexBufferToken() : x18_(0), x1c_(0), mComponentMask(0) {}

CGraphicsVertexBufferToken::~CGraphicsVertexBufferToken() {}

const SVertexDataComponent*
CGraphicsVertexBufferToken::GetComponent(EVertexComponent component) const {
  for (const SVertexDataComponent& candidate : mComponents) {
    if (candidate.mComponent == component) {
      return &candidate;
    }
  }
  return nullptr;
}

uint CGraphicsVertexBufferToken::GetBufferStride(uint buffer) const {
  return GetStrideForBuffer(mComponents, buffer);
}

uint CGraphicsVertexBufferToken::GetStrideForBuffer(const TVertexDataComponents& components,
                                                    uint buffer) {
  for (const SVertexDataComponent& component : components) {
    if (component.mBuffer == buffer) {
      return component.mStride;
    }
  }
  return 0;
}

void CGraphicsVertexBufferToken::AccumulateComponents(TVertexDataComponents& components) {
  if (mComponents.empty()) {
    mComponents.swap(components);
    rstl::sort(mComponents.begin(), mComponents.end(), compare_vertex_data_components);
    for (const SVertexDataComponent& component : mComponents) {
      mComponentMask |= 1 << component.mComponent;
    }
    return;
  }
  mComponents.reserve(ulong(long(components.size()) + mComponents.size()));
  bool added = false;
  const TVertexDataComponents::iterator first = mComponents.begin();
  const TVertexDataComponents::iterator last = mComponents.end();
  for (TVertexDataComponents::iterator it = components.begin(); it != components.end(); ++it) {
    TVertexDataComponents::iterator same = first;
    while (same != last && (*same).mComponent != (*it).mComponent) {
      ++same;
    }
    if (same != last) {
      *same = *it;
    } else {
      mComponents.push_back(*it);
      mComponentMask |= 1 << (*it).mComponent;
      added = true;
    }
  }
  if (added) {
    rstl::sort(mComponents.begin(), mComponents.end(), compare_vertex_data_components);
  }
}

CScopedGraphicsVertexBufferLocker::CScopedGraphicsVertexBufferLocker(
    CGraphicsDeviceContext& context, CGraphicsVertexBufferToken& token, uint buffer,
    CGraphicsVertexBufferToken::ELockType type, const SGraphicsBufferLockRange* range)
: mContext(context), mToken(token), mBuffer(buffer), mData(nullptr) {
  if (range != nullptr) {
    mRange = *range;
  }
  mData = mToken.LockBuffer(mContext, mBuffer, type, mRange.valid() ? &*mRange : nullptr);
}

CScopedGraphicsVertexBufferLocker::CScopedGraphicsVertexBufferLocker(
    CScopedGraphicsVertexBufferLocker&& other)
: mContext(other.mContext)
, mToken(other.mToken)
, mBuffer(other.mBuffer)
, mData(other.mData)
, mRange(other.mRange) {
  other.mData = nullptr;
}

CScopedGraphicsVertexBufferLocker::~CScopedGraphicsVertexBufferLocker() {
  if (mData != nullptr) {
    mToken.UnlockBuffer(mContext, mBuffer, mRange.valid() ? &*mRange : nullptr);
    mData = nullptr;
  }
}

typedef const bool TCompareVertexDataComponents(const SVertexDataComponent&,
                                                const SVertexDataComponent&);
template void rstl::sort< TVertexDataComponents::iterator, TCompareVertexDataComponents >(
    TVertexDataComponents::iterator first, TVertexDataComponents::iterator last,
    TCompareVertexDataComponents& cmp);
template void TVertexDataComponents::insert_into(iterator at, ulong count, iterator in);
