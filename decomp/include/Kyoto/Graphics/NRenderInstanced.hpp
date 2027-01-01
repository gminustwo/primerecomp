#pragma once

#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/initializer_list.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInstanceBuffer;

// Many copies of a model drawn at once: what differs between them goes into vertex buffers of its own. The names of
// fields and enum values are guesses.
namespace NRenderInstanced {
typedef rstl::tracked_allocator< IAllocator::ECategory(7), IAllocator::EHint(0), 8 > TAllocator;
typedef rstl::enum_bit_field< EVertexComponent, uint, EVertexComponent(32) > TComponents;

enum EInstanceBufferType : int {
  kIBT_None = -1,
  kIBT_Model, // the same for all of a copy's meshes
  kIBT_Mesh,
};
enum EComponentMask { kCM_X, kCM_Y, kCM_Z, kCM_W, kCM_Count };
typedef rstl::enum_bit_field< EComponentMask, uchar, kCM_Count > TComponentMask;
extern const TComponentMask skMask_XY;
extern const TComponentMask skMask_XYZ;
extern const TComponentMask skMask_XYZW;
extern const TComponentMask skMask_W;
enum EComponentFormat : int { kCF_Float, kCF_8Bit, kCF_16Bit };

// Where a component is: in which buffer, and how many bytes after the start of the copy's part.
struct SInstancingSlot {
  short mBuffer = -1;
  short mOffset = -1;
};
CHECK_SIZEOF(SInstancingSlot, 0x4);
bool is_valid_slot(const SInstancingSlot& slot);

struct SInstanceDataEntry {
  SInstanceDataEntry(const TComponents& components, uint stride, uint buffer, EInstanceBufferType type);

  TComponents mComponents;
  uint mStride;
  uint mBuffer;
  EInstanceBufferType mType;
};
CHECK_SIZEOF(SInstanceDataEntry, 0x10);

class CInstanceDataComponent {
public:
  CInstanceDataComponent(uint buffer, EVertexComponent component, EVertexDataFormat format);
  uint GetBufferIndex() const;
  EVertexComponent GetVertexComponent() const;
  EVertexDataFormat GetVertexDataFormat() const;

private:
  uchar mBuffer;
  uchar mComponent;
  uchar mFormat;
};
CHECK_SIZEOF(CInstanceDataComponent, 0x3);

// Where the data of the copies goes while it is written.
class CSerializationInfo {
public:
  CSerializationInfo(const void* owner);
  void SetBufferAndStride(EInstanceBufferType type, uchar* buffer, uint stride);
  void IncrementBuffersForInstance();
  uchar* BufferDataBytes(const SInstancingSlot& slot);
  uint GetBufferStrideBytes(const SInstancingSlot& slot) const;

  inline void SetIndex(uint index) { mIndex = index; }
  inline uint GetIndex() const { return mIndex; }
  inline void SetCount(uint count) { x1c_ = count; } // the name is a guess
  inline const void* GetOwner() const { return mOwner; }

private:
  uchar* mBuffers[2];
  uint mStrides[2];
  uint mIndex;
  uint x1c_;
  const void* mOwner;
};
CHECK_SIZEOF(CSerializationInfo, 0x28);

typedef void (*FSerialize)(CSerializationInfo& info, const void* context);
typedef rstl::reserved_vector< FSerialize, 8 > TSerializationFunctions;
typedef rstl::reserved_vector< const void*, 8 > TSerializationContexts;

class CSerializationHelper {
public:
  CSerializationHelper(const void* owner, const TSerializationFunctions& functions);
  void PrepareModelBufferForWrite(CInstanceBuffer& buffer, uint instanceCount);
  void PrepareMeshBufferForWrite(CInstanceBuffer& buffer, uint instanceCount, uint meshCount);
  void SerializeForInstance(const TSerializationContexts& contexts, uint index);
  void IncrementBuffersForInstance();

  inline CSerializationInfo& Info() { return mInfo; } // the name is a guess

private:
  CSerializationInfo mInfo;
  uchar* mStarts[2];
  const TSerializationFunctions& mFunctions;
};
CHECK_SIZEOF(CSerializationHelper, 0x40);

// What there is for each copy, and who writes it.
struct SInstanceDataDesc {
  SInstanceDataDesc();
  SInstanceDataDesc(std::initializer_list< SInstanceDataEntry > buffers);

  rstl::vector< SInstanceDataEntry, TAllocator > mBuffers;
  TComponents mComponentMask; // of all buffers
  rstl::vector< CInstanceDataComponent, TAllocator > mComponents;
  TSerializationFunctions mFunctions;
  TSerializationContexts mContexts;
};
CHECK_SIZEOF(SInstanceDataDesc, 0xb8);

// One vertex buffer while a frame's data is written to it.
struct SInstanceBufferDesc {
  SInstanceBufferDesc();

  TComponents mComponents;
  uint mBuffer;
  uint mRequiredSize;
  uint mStride;
  uint mWritten; // in bytes
  uint mCapacity;
  uchar* mData;
};
CHECK_SIZEOF(SInstanceBufferDesc, 0x20);

typedef rstl::ncrc_ptr< CGraphicsVertexBufferToken > TVertexBuffer;
TVertexBuffer build_instance_buffer(const SInstanceDataDesc& desc, uint size);
TVertexBuffer build_instance_buffer(const SInstanceDataDesc& desc,
                                    rstl::vector< SInstanceBufferDesc, TAllocator >& buffers, uint size);
TVertexBuffer build_instance_buffer_from_components(CGraphicsVertexComponentCollector&& components, uint size);

// Data that is kept from one frame to the next.
class CInstancingBufferData {
public:
  CInstancingBufferData(rstl::single_ptr< uchar >&& data, uint size, const TComponents& components);
  ~CInstancingBufferData();
  bool CheckReadyForUse();
  void FreeToGPU();

  inline uchar* Data() { return mData.get(); }
  inline uint GetSize() const { return mSize; }

private:
  rstl::single_ptr< uchar > mData;
  uint mSize;
  rstl::optional_object< ulong > mFence; // while the graphics card may still read it; what is in it is a guess
  TComponents mComponents;
};
CHECK_SIZEOF(CInstancingBufferData, 0x28);

struct SDataSegment {
  SDataSegment(const rstl::ncrc_ptr< CInstancingBufferData >& data, uint x10, uint x14, uint x18);

  rstl::ncrc_ptr< CInstancingBufferData > mData;
  uint x10_;
  uint x14_;
  uint x18_;
};
CHECK_SIZEOF(SDataSegment, 0x20);

struct SInstancingComponent {
  SInstancingComponent(EVertexComponent component, TComponentMask mask, EComponentFormat format);

  EVertexComponent mComponent;
  TComponentMask mMask;
  EComponentFormat mFormat;
};
CHECK_SIZEOF(SInstancingComponent, 0xc);

// Collects what the parts of a model have to say about each copy, then decides where all of it goes.
class CInstancingRegistration {
public:
  // slot gets the place of the component with the smallest number.
  void AddComponentRegistration(EInstanceBufferType type,
                                const rstl::memory_array< const SInstancingComponent >& components,
                                SInstancingSlot* slot);
  void AddComponentRegistration(EInstanceBufferType type,
                                const std::initializer_list< SInstancingComponent >& components,
                                SInstancingSlot* slot);
  void AddSerializationFunction(FSerialize function, const void* context);
  void MergeSerializationFunctionsAndContexts(const CInstancingRegistration& other);
  void MergeRegistrations(const CInstancingRegistration& other);
  void FinalizeComponents(SInstanceDataDesc& desc);
  void GetSlotInformation(EVertexComponent component, SInstancingSlot& slot) const;

  inline const TSerializationFunctions& GetFunctions() const { return mFunctions; }
  inline const TSerializationContexts& GetContexts() const { return mContexts; }

private:
  struct SBufferEntry {
    SBufferEntry(EInstanceBufferType type, EVertexComponent component, TComponentMask mask, EComponentFormat format);

    EInstanceBufferType mType;
    EVertexComponent mComponent;
    TComponentMask mMask;
    EComponentFormat mFormat;
    EVertexDataFormat mDataFormat;
    uint mOffset;
    uint mSize;
  };
  struct SSlotEntry {
    SSlotEntry(SInstancingSlot& slot, EVertexComponent component);

    SInstancingSlot* mSlot;
    EVertexComponent mComponent;
  };

  static EVertexDataFormat PickDataFormatForBuffer(const SBufferEntry& entry);
  // formats has one for each number of parts, from one to four.
  static EVertexDataFormat PickDataFormatForMask(EVertexComponent component, TComponentMask mask,
                                                 const EVertexDataFormat* formats);
  inline void AddComponents(EInstanceBufferType type, const SInstancingComponent* first,
                            const SInstancingComponent* last, SInstancingSlot* slot);

  rstl::reserved_vector< SBufferEntry, 16 > mEntries;
  rstl::reserved_vector< SSlotEntry, 16 > mSlots;
  TSerializationFunctions mFunctions;
  TSerializationContexts mContexts;
};
CHECK_SIZEOF(CInstancingRegistration, 0x360);

// The place of each copy and what else every model has.
void add_basic_instancing_components(CInstancingRegistration& registration, SInstancingSlot* slot);
void add_vertex_paint_instancing_components(CInstancingRegistration& registration, SInstancingSlot* modelSlot,
                                            SInstancingSlot* meshSlot);
} // namespace NRenderInstanced
