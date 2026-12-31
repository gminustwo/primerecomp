#include "Kyoto/Graphics/NRenderInstanced.hpp"

#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CInstanceBuffer.hpp"
#include "rstl/algorithm.hpp"

const NRenderInstanced::TComponentMask NRenderInstanced::skMask_W(kCM_W);
const NRenderInstanced::TComponentMask NRenderInstanced::skMask_XY(uchar(1 << kCM_X | 1 << kCM_Y));
const NRenderInstanced::TComponentMask NRenderInstanced::skMask_XYZ(uchar(1 << kCM_X | 1 << kCM_Y | 1 << kCM_Z));
const NRenderInstanced::TComponentMask NRenderInstanced::skMask_XYZW(uchar(1 << kCM_X | 1 << kCM_Y | 1 << kCM_Z | 1 << kCM_W));

namespace NRenderInstanced {

bool is_valid_slot(const SInstancingSlot& slot) { return slot.mBuffer >= 0 && slot.mOffset >= 0; }

SInstanceBufferDesc::SInstanceBufferDesc()
: mBuffer(0), mRequiredSize(0), mStride(0), mWritten(0), mCapacity(0), mData(nullptr) {}

CSerializationInfo::CSerializationInfo(const void* owner)
: mBuffers(), mStrides(), mIndex(0), x1c_(0), mOwner(owner) {}

void CSerializationInfo::SetBufferAndStride(EInstanceBufferType type, uchar* buffer, uint stride) {
  mBuffers[type] = buffer;
  mStrides[type] = stride;
}

void CSerializationInfo::IncrementBuffersForInstance() {
  mBuffers[0] += mStrides[0];
  mBuffers[1] += mStrides[1];
}

uchar* CSerializationInfo::BufferDataBytes(const SInstancingSlot& slot) {
  return mBuffers[slot.mBuffer] + slot.mOffset;
}

uint CSerializationInfo::GetBufferStrideBytes(const SInstancingSlot& slot) const { return mStrides[slot.mBuffer]; }

CSerializationHelper::CSerializationHelper(const void* owner, const TSerializationFunctions& functions)
: mInfo(owner), mStarts(), mFunctions(functions) {}

void CSerializationHelper::PrepareModelBufferForWrite(CInstanceBuffer& buffer, uint instanceCount) {
  uchar* const data = buffer.PrepareRegionForWrite(kIBT_Model, instanceCount);
  mInfo.SetBufferAndStride(kIBT_Model, data, buffer.GetStride(kIBT_Model));
  mStarts[kIBT_Model] = data;
}

void CSerializationHelper::PrepareMeshBufferForWrite(CInstanceBuffer& buffer, uint instanceCount, uint meshCount) {
  uchar* const data = buffer.PrepareRegionForWrite(kIBT_Mesh, meshCount * instanceCount);
  mInfo.SetBufferAndStride(kIBT_Mesh, data, buffer.GetStride(kIBT_Mesh) * meshCount);
  mStarts[kIBT_Mesh] = data;
}

void CSerializationHelper::SerializeForInstance(const TSerializationContexts& contexts, uint index) {
  mInfo.SetIndex(index);
  for (int i = 0; i < mFunctions.size(); ++i) {
    mFunctions[i](mInfo, contexts[i]);
  }
}

void CSerializationHelper::IncrementBuffersForInstance() { mInfo.IncrementBuffersForInstance(); }

SInstanceDataEntry::SInstanceDataEntry(const TComponents& components, uint stride, uint buffer,
                                       EInstanceBufferType type)
: mComponents(components), mStride(stride), mBuffer(buffer), mType(type) {}

CInstanceDataComponent::CInstanceDataComponent(uint buffer, EVertexComponent component, EVertexDataFormat format)
: mBuffer(uchar(buffer)), mComponent(uchar(component)), mFormat(uchar(format)) {}

uint CInstanceDataComponent::GetBufferIndex() const { return mBuffer; }

EVertexComponent CInstanceDataComponent::GetVertexComponent() const { return EVertexComponent(mComponent); }

EVertexDataFormat CInstanceDataComponent::GetVertexDataFormat() const { return EVertexDataFormat(mFormat); }

SInstanceDataDesc::SInstanceDataDesc() {}

SInstanceDataDesc::SInstanceDataDesc(std::initializer_list< SInstanceDataEntry > buffers)
: mBuffers(buffers.begin(), buffers.end(), TAllocator()) {
  for (const SInstanceDataEntry& buffer : mBuffers) {
    mComponentMask = TComponents(mComponentMask.GetBits() | buffer.mComponents.GetBits());
  }
}

TVertexBuffer build_instance_buffer(const SInstanceDataDesc& desc, uint size) {
  SBuildVertexBufferParams params;
  params.mVertexCount = 0;
  params.x24_ = 2;
  {
    CGraphicsVertexComponentCollector collector(uint(desc.mComponents.size()));
    for (const CInstanceDataComponent& component : desc.mComponents) {
      collector.Add(component.GetBufferIndex(), component.GetVertexComponent(), component.GetVertexDataFormat());
    }
    collector.MarkInstanced(1);
    collector.Finalize();
    params.TakeOrAppendComponents(rstl::move(collector.Components()));
  }
  params.mBuffers.reserve(uint(desc.mBuffers.size()));
  for (const SInstanceDataEntry& buffer : desc.mBuffers) {
    params.mBuffers.push_back(SVertexDataBuffer(buffer.mBuffer, EBufferType(1), rstl::auto_ptr< uchar >(), size));
  }
  return CGraphicsUtil::BuildVertexBufferFromParams(params);
}

TVertexBuffer build_instance_buffer(const SInstanceDataDesc& desc,
                                    rstl::vector< SInstanceBufferDesc, TAllocator >& buffers, uint size) {
  buffers.resize(uint(desc.mBuffers.size()));
  for (int i = 0; i < desc.mBuffers.size(); ++i) {
    buffers[i].mStride = desc.mBuffers[i].mStride;
    buffers[i].mComponents = desc.mBuffers[i].mComponents;
    buffers[i].mBuffer = uint(i);
  }
  return build_instance_buffer(desc, size);
}

TVertexBuffer build_instance_buffer_from_components(CGraphicsVertexComponentCollector&& components, uint size) {
  SBuildVertexBufferParams params;
  params.mVertexCount = 0;
  params.x24_ = 2;
  params.mComponents = rstl::move(components.Components());
  params.mBuffers.reserve(1);
  params.mBuffers.push_back(SVertexDataBuffer(0, EBufferType(1), rstl::auto_ptr< uchar >(), size));
  return CGraphicsUtil::BuildVertexBufferFromParams(params);
}

CInstancingBufferData::CInstancingBufferData(rstl::single_ptr< uchar >&& data, uint size,
                                             const TComponents& components)
: mData(rstl::move(data)), mSize(size), mComponents(components) {}

CInstancingBufferData::~CInstancingBufferData() {}

bool CInstancingBufferData::CheckReadyForUse() { return !mFence.valid(); }

void CInstancingBufferData::FreeToGPU() {}

SDataSegment::SDataSegment(const rstl::ncrc_ptr< CInstancingBufferData >& data, uint x10, uint x14, uint x18)
: mData(data), x10_(x10), x14_(x14), x18_(x18) {}

SInstancingComponent::SInstancingComponent(EVertexComponent component, TComponentMask mask, EComponentFormat format)
: mComponent(component), mMask(mask), mFormat(format) {}

inline void CInstancingRegistration::AddComponents(EInstanceBufferType type, const SInstancingComponent* first,
                                                   const SInstancingComponent* last, SInstancingSlot* slot) {
  if (first == last) {
    return;
  }
  EVertexComponent smallest = first->mComponent;
  for (; first != last; ++first) {
    if (first->mComponent < smallest) {
      smallest = first->mComponent;
    }
    SBufferEntry* const entry = rstl::find_if(mEntries.begin(), mEntries.end(), [first](const SBufferEntry& other) {
      return other.mComponent == first->mComponent;
    });
    if (entry != mEntries.end()) {
      entry->mMask = TComponentMask(uchar(entry->mMask.GetBits() | first->mMask.GetBits()));
    } else {
      mEntries.push_back(SBufferEntry(type, first->mComponent, first->mMask, first->mFormat));
    }
  }
  if (slot != nullptr) {
    mSlots.push_back(SSlotEntry(*slot, smallest));
  }
}

void CInstancingRegistration::AddComponentRegistration(
    EInstanceBufferType type, const rstl::memory_array< const SInstancingComponent >& components,
    SInstancingSlot* slot) {
  AddComponents(type, components.begin(), components.end(), slot);
}

void CInstancingRegistration::AddComponentRegistration(
    EInstanceBufferType type, const std::initializer_list< SInstancingComponent >& components,
    SInstancingSlot* slot) {
  AddComponents(type, components.begin(), components.end(), slot);
}

void CInstancingRegistration::AddSerializationFunction(FSerialize function, const void* context) {
  mFunctions.push_back(function);
  mContexts.push_back(context);
}

void CInstancingRegistration::MergeSerializationFunctionsAndContexts(const CInstancingRegistration& other) {
  mFunctions.insert(mFunctions.end(), other.mFunctions.begin(), other.mFunctions.end());
  mContexts.insert(mContexts.end(), other.mContexts.begin(), other.mContexts.end());
}

void CInstancingRegistration::MergeRegistrations(const CInstancingRegistration& other) {
  for (const SBufferEntry& added : other.mEntries) {
    SBufferEntry* const entry = rstl::find_if(mEntries.begin(), mEntries.end(), [&added](const SBufferEntry& own) {
      return own.mComponent == added.mComponent;
    });
    if (entry != mEntries.end()) {
      entry->mMask = TComponentMask(uchar(entry->mMask.GetBits() | added.mMask.GetBits()));
    } else {
      mEntries.push_back(added);
    }
  }
  mSlots.insert(mSlots.end(), other.mSlots.begin(), other.mSlots.end());
}

void CInstancingRegistration::FinalizeComponents(SInstanceDataDesc& desc) {
  rstl::sort(mEntries.begin(), mEntries.end(),
             [](const SBufferEntry& a, const SBufferEntry& b) { return a.mComponent < b.mComponent; });

  uint strides[2] = {0, 0};
  for (SBufferEntry& entry : mEntries) {
    entry.mDataFormat = PickDataFormatForBuffer(entry);
    entry.mSize = get_vertex_data_format_byte_size(entry.mDataFormat);
    entry.mOffset = strides[entry.mType];
    strides[entry.mType] += entry.mSize;
  }
  for (const SSlotEntry& slot : mSlots) {
    GetSlotInformation(slot.mComponent, *slot.mSlot);
  }

  uint last = 0;
  for (const SBufferEntry& entry : mEntries) {
    if (last <= uint(entry.mType)) {
      last = uint(entry.mType);
    }
  }
  desc.mBuffers.reserve(last + 1);
  for (uint i = 0; i < last + 1; ++i) {
    uint components = 0;
    EInstanceBufferType type = kIBT_None;
    for (const SBufferEntry& entry : mEntries) {
      if (uint(entry.mType) == i) {
        const uint component = 1u << (entry.mComponent & 31);
        components |= component;
        desc.mComponentMask = TComponents(desc.mComponentMask.GetBits() | component);
        type = entry.mType;
      }
    }
    // For a type without components the game reads what is in front of the strides.
    desc.mBuffers.push_back(SInstanceDataEntry(TComponents(components), strides[type], i, type));
  }

  desc.mComponents.reserve(uint(mEntries.size()));
  for (const SBufferEntry& entry : mEntries) {
    desc.mComponents.push_back(CInstanceDataComponent(uint(entry.mType), entry.mComponent, entry.mDataFormat));
  }
  desc.mFunctions = mFunctions;
  desc.mContexts = mContexts;
}

EVertexDataFormat CInstancingRegistration::PickDataFormatForBuffer(const SBufferEntry& entry) {
  static const EVertexDataFormat skFloatFormats[] = {kVDF_15, kVDF_Float2, kVDF_Float3, kVDF_Float4};
  static const EVertexDataFormat sk8BitFormats[] = {kVDF_1, kVDF_10, kVDF_22, kVDF_22};
  static const EVertexDataFormat sk16BitFormats[] = {kVDF_13, kVDF_27, kVDF_35, kVDF_38};
  switch (entry.mFormat) {
  case kCF_Float:
    return PickDataFormatForMask(entry.mComponent, entry.mMask, skFloatFormats);
  case kCF_8Bit:
    return PickDataFormatForMask(entry.mComponent, entry.mMask, sk8BitFormats);
  case kCF_16Bit:
    return PickDataFormatForMask(entry.mComponent, entry.mMask, sk16BitFormats);
  }
  return EVertexDataFormat(-1);
}

void CInstancingRegistration::GetSlotInformation(EVertexComponent component, SInstancingSlot& slot) const {
  for (const SBufferEntry& entry : mEntries) {
    if (entry.mComponent == component) {
      slot.mBuffer = short(entry.mType);
      slot.mOffset = short(entry.mOffset);
      return;
    }
  }
}

EVertexDataFormat CInstancingRegistration::PickDataFormatForMask(EVertexComponent component, TComponentMask mask,
                                                                 const EVertexDataFormat* formats) {
  if (mask.GetBits() == 0xf) {
    return formats[3];
  }
  switch (component) {
  case kVC_20:
    return formats[1];
  case kVC_21:
    return formats[2];
  case kVC_23: {
    EVertexDataFormat format = EVertexDataFormat(-1);
    if (mask.Has(kCM_X)) {
      format = formats[0];
    }
    if (mask.Has(kCM_Y)) {
      format = formats[1];
    }
    if (mask.Has(kCM_Z)) {
      format = formats[2];
    }
    if (mask.Has(kCM_W)) {
      format = formats[3];
    }
    return format;
  }
  default:
    return formats[3];
  }
}

CInstancingRegistration::SBufferEntry::SBufferEntry(EInstanceBufferType type, EVertexComponent component,
                                                    TComponentMask mask, EComponentFormat format)
: mType(type)
, mComponent(component)
, mMask(mask)
, mFormat(format)
, mDataFormat(EVertexDataFormat(-1))
, mOffset(0)
, mSize(0) {}

CInstancingRegistration::SSlotEntry::SSlotEntry(SInstancingSlot& slot, EVertexComponent component)
: mSlot(&slot), mComponent(component) {}

void add_basic_instancing_components(CInstancingRegistration& registration, SInstancingSlot* slot) {
  registration.AddComponentRegistration(kIBT_Model,
                                        {SInstancingComponent(kVC_14, TComponentMask(2), kCF_8Bit),
                                         SInstancingComponent(kVC_Color1, TComponentMask(0xf), kCF_Float),
                                         SInstancingComponent(kVC_16, TComponentMask(0xf), kCF_Float),
                                         SInstancingComponent(kVC_17, TComponentMask(0xf), kCF_Float),
                                         SInstancingComponent(kVC_18, TComponentMask(0xf), kCF_Float)},
                                        slot);
}

void add_vertex_paint_instancing_components(CInstancingRegistration& registration, SInstancingSlot* modelSlot,
                                            SInstancingSlot* meshSlot) {
  registration.AddComponentRegistration(kIBT_Model, {SInstancingComponent(kVC_14, TComponentMask(0xc), kCF_8Bit)},
                                        modelSlot);
  registration.AddComponentRegistration(kIBT_Mesh, {SInstancingComponent(kVC_23, TComponentMask(1), kCF_16Bit)},
                                        meshSlot);
}

} // namespace NRenderInstanced
