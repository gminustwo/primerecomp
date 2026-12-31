#include "Kyoto/Graphics/CShaderInputMap_NVN.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_by_doubling.hpp"

// NVN's formats of vertex attributes, by EVertexDataFormat.
static const uint skFormats[] = {
    0x01, 0x03, 0x02, 0x04, 0x06, 0x08, 0x07, 0x09, 0x05, 0x0d, 0x0f, 0x0e, 0x10, 0x0b,
    0x0c, 0x0a, 0x12, 0x14, 0x13, 0x15, 0x11, 0x25, 0x27, 0x26, 0x28, 0x3d, 0x3e, 0x17,
    0x18, 0x16, 0x2a, 0x2c, 0x2b, 0x2d, 0x29, 0x23, 0x24, 0x22, 0x2f, 0x30, 0x2e,
};
static const uint kNumFormats = sizeof(skFormats) / sizeof(skFormats[0]);

static inline uint GetFormatNVN(EVertexDataFormat format) {
  return uint(format) < kNumFormats ? skFormats[format] : 0x9d;
}

// The buffers of the instances come after those of the vertices.
static const uint kNumBuffers = 16;

static inline uint GetBufferSlot(const CShaderInputMap_NVN::SVertexInput& input) {
  return input.mKind == kVBK_Instances ? input.mBuffer + kNumBuffers : input.mBuffer;
}

SFetchDataDesc::SFetchDataDesc()
: mAttribs(mMemory), mStreams(mMemory), mStreamKinds(mMemory), mStreamBuffers(mMemory) {}

CShaderInputMap_NVN::CShaderInputMap_NVN() {}

CShaderInputMap_NVN::~CShaderInputMap_NVN() {}

TShaderInputMappingID CShaderInputMap_NVN::MapIdForShader(const SShaderVertexLayoutEntry* entries,
                                                          uint count) {
  SShaderInput inputs[kMaxInputs];
  uint components = 0;
  int maxLocation = 0;
  for (uint i = 0; i < count; ++i) {
    inputs[i].mComponent = entries[i].mComponent;
    components |= uint(1ul << uint(entries[i].mComponent));
    const int location = entries[i].mLocation;
    if (location >= maxLocation) {
      maxLocation = location;
    }
    inputs[i].mLocation = location;
  }
  return MapIdForShaderDesc(TVertexComponents(components), inputs, count, maxLocation);
}

TShaderInputMappingID CShaderInputMap_NVN::MapIdForShaderDesc(TVertexComponents components,
                                                              const SShaderInput* inputs,
                                                              uint count, int maxLocation) {
  mLock.AcquireReaderLock();
  uint id = FindShaderInputDesc(components, inputs, count);
  mLock.ReleaseReaderLock();
  if (id == kSIM_None) {
    mLock.AcquireWriterLock();
    id = FindShaderInputDesc(components, inputs, count);
    if (id == kSIM_None) {
      CMemory::COverrideAllocationHintPusher hint(IAllocator::EHint(0x100));
      if (uint(mShaderInputs.capacity()) < uint(mShaderInputs.size() + 1)) {
        mShaderInputs.reserve(ulong(long(mShaderInputs.capacity()) + kGrowBy));
      }
      mShaderInputs.push_back(SShaderInputDesc());
      SShaderInputDesc& desc = mShaderInputs.back();
      desc.mComponents = components;
      if (count != 0) {
        SShaderInput* const copy =
            new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(6)) SShaderInput[count];
        CBasics::FastMemCopy(copy, inputs, count * sizeof(SShaderInput));
        desc.mInputs.reset(copy);
        desc.mMaxLocation = maxLocation;
      }
      id = uint(mShaderInputs.size() - 1);
    }
    mLock.ReleaseWriterLock();
  }
  return TShaderInputMappingID(id);
}

TVertexInputMappingID
CShaderInputMap_NVN::MapIdForComponents(const SVertexDataComponent* components, uint count) {
  SVertexInput inputs[kMaxInputs];
  uint present = 0;
  for (uint i = 0; i < count; ++i) {
    const SVertexDataComponent& component = components[i];
    SVertexInput& input = inputs[i];
    input.mComponent = component.mComponent;
    input.mKind = kVBK_Vertices;
    input.mBuffer = component.mBuffer;
    input.mOffset = component.mOffset;
    input.mStride = component.mStride;
    input.mFormat = GetFormatNVN(component.mFormat);
    input.mStepRate = component.mInstanceStepRate;
    present |= uint(1ul << uint(component.mComponent));
  }
  return MapIdForVertexDesc(TVertexComponents(present), inputs, count);
}

TVertexInputMappingID CShaderInputMap_NVN::MapIdForVertexDesc(TVertexComponents components,
                                                              const SVertexInput* inputs,
                                                              uint count) {
  mLock.AcquireReaderLock();
  uint id = FindVertexInputDesc(components, inputs, count);
  mLock.ReleaseReaderLock();
  if (id == kVIM_None) {
    mLock.AcquireWriterLock();
    id = FindVertexInputDesc(components, inputs, count);
    if (id == kVIM_None) {
      CMemory::COverrideAllocationHintPusher hint(IAllocator::EHint(0x100));
      if (uint(mVertexInputs.capacity()) < uint(mVertexInputs.size() + 1)) {
        mVertexInputs.reserve(ulong(long(mVertexInputs.capacity()) + kGrowBy));
      }
      mVertexInputs.push_back(SVertexInputDesc());
      SVertexInputDesc& desc = mVertexInputs.back();
      desc.mComponents = components;
      desc.mCount = count;
      if (count != 0) {
        SVertexInput* const copy =
            new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(6)) SVertexInput[count];
        CBasics::FastMemCopy(copy, inputs, count * sizeof(SVertexInput));
        desc.mInputs.reset(copy);
      }
      id = uint(mVertexInputs.size() - 1);
    }
    mLock.ReleaseWriterLock();
  }
  return TVertexInputMappingID(id);
}

TVertexInputMappingID
CShaderInputMap_NVN::MapIdForMergedVertexBuffers(TVertexInputMappingID vertices,
                                                 TVertexInputMappingID instances) {
  const TMergedKey key(vertices, instances);
  mMergedLock.AcquireReaderLock();
  if (const TVertexInputMappingID* found = mMerged.find_sorted(key)) {
    const TVertexInputMappingID id = *found;
    mMergedLock.ReleaseReaderLock();
    return id;
  }
  mMergedLock.ReleaseReaderLock();

  mMergedLock.AcquireWriterLock();
  TVertexInputMappingID id;
  if (const TVertexInputMappingID* found = mMerged.find_sorted(key)) {
    id = *found;
  } else {
    mLock.AcquireReaderLock();
    const SVertexInputDesc& ofInstances = mVertexInputs[ulong(instances)];
    const SVertexInputDesc& ofVertices = mVertexInputs[ulong(vertices)];
    const uint instanceComponents = ofInstances.mComponents.GetBits();
    const uint vertexComponents = ofVertices.mComponents.GetBits();
    if ((vertexComponents & instanceComponents) == 0) {
      SVertexInput inputs[kMaxInputs];
      uint count = 0;
      for (uint i = 0; i < ofVertices.mCount; ++i) {
        inputs[count] = ofVertices.mInputs.get()[i];
        inputs[count].mKind = kVBK_Vertices;
        ++count;
      }
      for (uint i = 0; i < ofInstances.mCount; ++i) {
        inputs[count] = ofInstances.mInputs.get()[i];
        inputs[count].mKind = kVBK_Instances;
        ++count;
      }
      rstl::sort(inputs, inputs + count, CompareVertexInputs);
      mLock.ReleaseReaderLock();
      id = MapIdForVertexDesc(TVertexComponents(vertexComponents | instanceComponents), inputs,
                              count);
      rstl::reserve_by_doubling(mMerged, ulong(long(mMerged.size())) + 1, 1);
      mMerged.insert_sorted(key, id);
    } else {
      mLock.ReleaseReaderLock();
      id = kVIM_None;
    }
  }
  mMergedLock.ReleaseWriterLock();
  return id;
}

bool CShaderInputMap_NVN::CompareVertexInputs(const SVertexInput& a, const SVertexInput& b) {
  return a.mComponent <= b.mComponent;
}

const SFetchDataDesc*
CShaderInputMap_NVN::FindOrBuildShaderFetchData(TShaderInputMappingID shader,
                                                TVertexInputMappingID vertices) {
  const TFetchKey key(shader, vertices);
  mLock.AcquireReaderLock();
  if (const rstl::auto_ptr< SFetchDataDesc >* found = mFetchData.find_sorted(key)) {
    const SFetchDataDesc* const desc = found->get();
    mLock.ReleaseReaderLock();
    return desc;
  }
  mLock.ReleaseReaderLock();

  CScopedWriterLock lock(mLock);
  if (const rstl::auto_ptr< SFetchDataDesc >* found = mFetchData.find_sorted(key)) {
    return found->get();
  }
  const SVertexInputDesc& vertexDesc = mVertexInputs[ulong(vertices)];
  const SShaderInputDesc& shaderDesc = mShaderInputs[ulong(shader)];
  const uint wanted = shaderDesc.mComponents.GetBits();
  if ((wanted & ~vertexDesc.mComponents.GetBits()) != 0) {
    return nullptr;
  }

  static const uchar kNoStream = 0xff;
  uchar streams[2 * kNumBuffers];
  for (uchar& stream : streams) {
    stream = kNoStream;
  }
  CMath::CountBits(wanted); // for a check that is gone
  CMath::CountBits(vertexDesc.mComponents.GetBits());

  const SShaderInput* const shaderInputs = shaderDesc.mInputs.get();
  const SVertexInput* const vertexInputs = vertexDesc.mInputs.get();
  uint numStreams = 0;
  uint buffers = 0;
  for (uint i = 0; i < vertexDesc.mCount; ++i) {
    if (((wanted >> (uint(vertexInputs[i].mComponent) & 31)) & 1) != 0) {
      const uint bit = 1u << (GetBufferSlot(vertexInputs[i]) & 31);
      if ((buffers & bit) == 0) {
        buffers |= bit;
        ++numStreams;
      }
    }
  }

  const uint numAttribs = uint(shaderDesc.mMaxLocation + 1);
  rstl::auto_ptr< SFetchDataDesc > desc(
      new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(6)) SFetchDataDesc, true);
  desc->mMemory = rstl::owned_memory_arena_allocator(rstl::calc_memory_size(
      {rstl::memory_description::of< EVertexBufferKind >(numStreams),
       rstl::memory_description::of< uchar >(numStreams),
       rstl::memory_description::of< NVNvertexAttribState >(numAttribs),
       rstl::memory_description::of< NVNvertexStreamState >(numStreams)}));
  desc->mStreamKinds.reserve(numStreams);
  desc->mStreamBuffers.reserve(numStreams);
  desc->mAttribs.resize_uninitialized(numAttribs);
  desc->mStreams.reserve(numStreams);
  for (NVNvertexAttribState& attrib : desc->mAttribs) {
    pfnc_nvnVertexAttribStateSetDefaults(&attrib);
  }

  // Both lists are in the order of the components.
  uint shaderInput = 0;
  uint vertexInput = 0;
  int component = 0;
  numStreams = 0;
  for (uint left = wanted; left != 0; left >>= 1, ++component) {
    if ((left & 1) == 0) {
      continue;
    }
    while (int(shaderInputs[shaderInput].mComponent) != component) {
      ++shaderInput;
    }
    while (int(vertexInputs[vertexInput].mComponent) != component) {
      ++vertexInput;
    }
    const SVertexInput& input = vertexInputs[vertexInput];
    const uint slot = GetBufferSlot(input);
    uint stream = streams[slot];
    if (stream == kNoStream) {
      stream = numStreams;
      desc->mStreams.push_back(NVNvertexStreamState());
      NVNvertexStreamState* const state = &desc->mStreams[stream];
      pfnc_nvnVertexStreamStateSetStride(state, input.mStride);
      pfnc_nvnVertexStreamStateSetDivisor(state, int(input.mStepRate));
      desc->mStreamKinds.push_back(input.mKind);
      desc->mStreamBuffers.push_back(uchar(input.mBuffer));
      streams[slot] = uchar(stream);
      ++numStreams;
    }
    NVNvertexAttribState* const attrib =
        &desc->mAttribs[ulong(uint(shaderInputs[shaderInput].mLocation))];
    pfnc_nvnVertexAttribStateSetFormat(attrib, input.mFormat, input.mOffset);
    pfnc_nvnVertexAttribStateSetStreamIndex(attrib, uchar(stream));
  }

  const SFetchDataDesc* const result = desc.get();
  rstl::reserve_by_doubling(mFetchData, ulong(long(mFetchData.size())) + 1, 1);
  mFetchData.insert_sorted(key, desc);
  return result;
}

CShaderInputMap_NVN::SVertexInputDesc::SVertexInputDesc() : mCount(0) {}

CShaderInputMap_NVN::SVertexInputDesc::~SVertexInputDesc() {}

bool CShaderInputMap_NVN::CompareShaderInputs(const SShaderInput& a, const SShaderInput& b) {
  if (a.mComponent != b.mComponent) {
    return a.mComponent < b.mComponent;
  }
  return a.mLocation < b.mLocation;
}

bool CShaderInputMap_NVN::EquateShaderInputs(const SShaderInput* a, const SShaderInput* b,
                                             uint count) {
  for (uint i = 0; i < count; ++i) {
    if (a[i].mComponent != b[i].mComponent || a[i].mLocation != b[i].mLocation) {
      return false;
    }
  }
  return true;
}

bool CShaderInputMap_NVN::EquateVertexInputs(const SVertexInput* a, const SVertexInput* b,
                                             uint count) {
  for (uint i = 0; i < count; ++i) {
    if (a[i].mKind != b[i].mKind || a[i].mBuffer != b[i].mBuffer || a[i].mOffset != b[i].mOffset ||
        a[i].mStride != b[i].mStride || a[i].mFormat != b[i].mFormat ||
        a[i].mStepRate != b[i].mStepRate || a[i].mComponent != b[i].mComponent) {
      return false;
    }
  }
  return true;
}

uint CShaderInputMap_NVN::FindVertexInputDesc(TVertexComponents components,
                                              const SVertexInput* inputs, uint count) const {
  const uint numDescs = uint(mVertexInputs.size());
  for (uint i = 0; i < numDescs; ++i) {
    const SVertexInputDesc& desc = mVertexInputs[i];
    if (desc.mComponents.GetBits() == components.GetBits() &&
        EquateVertexInputs(inputs, desc.mInputs.get(), count)) {
      return i;
    }
  }
  return kVIM_None;
}

uint CShaderInputMap_NVN::FindShaderInputDesc(TVertexComponents components,
                                              const SShaderInput* inputs, uint count) const {
  const uint numDescs = uint(mShaderInputs.size());
  for (uint i = 0; i < numDescs; ++i) {
    const SShaderInputDesc& desc = mShaderInputs[i];
    if (desc.mComponents.GetBits() == components.GetBits() &&
        EquateShaderInputs(inputs, desc.mInputs.get(), count)) {
      return i;
    }
  }
  return kSIM_None;
}

CShaderInputMapLocal_NVN::CShaderInputMapLocal_NVN()
: mLastKey(kSIM_None, kVIM_None), mLast(nullptr) {}

CShaderInputMapLocal_NVN::~CShaderInputMapLocal_NVN() {}

TVertexInputMappingID
CShaderInputMapLocal_NVN::MapIdForMergedVertexBuffers(CShaderInputMap_NVN& map,
                                                      TVertexInputMappingID vertices,
                                                      TVertexInputMappingID instances) {
  const TMergedKey key(vertices, instances);
  if (const TVertexInputMappingID* found = mMerged.find_sorted(key)) {
    return *found;
  }
  const TVertexInputMappingID id = map.MapIdForMergedVertexBuffers(vertices, instances);
  rstl::reserve_by_doubling(mMerged.keys(), ulong(long(mMerged.keys().size()) + 1), 1);
  rstl::reserve_by_doubling(mMerged.values(), ulong(long(mMerged.values().size()) + 1), 1);
  mMerged.insert_sorted(key, id);
  return id;
}

const SFetchDataDesc*
CShaderInputMapLocal_NVN::FindOrBuildShaderFetchData(CShaderInputMap_NVN& map,
                                                     TShaderInputMappingID shader,
                                                     TVertexInputMappingID vertices) {
  if (mLast != nullptr && mLastKey.first == shader && mLastKey.second == vertices) {
    return mLast;
  }
  const TFetchKey key(shader, vertices);
  if (const SFetchDataDesc* const* found = mFetchData.find_sorted(key)) {
    mLastKey = key;
    mLast = *found;
    return mLast;
  }
  const SFetchDataDesc* const desc = map.FindOrBuildShaderFetchData(shader, vertices);
  if (desc != nullptr) {
    rstl::reserve_by_doubling(mFetchData.keys(), ulong(long(mFetchData.keys().size()) + 1), 1);
    rstl::reserve_by_doubling(mFetchData.values(), ulong(long(mFetchData.values().size()) + 1), 1);
    mFetchData.insert_sorted(key, desc);
    mLast = nullptr;
  }
  return desc;
}
