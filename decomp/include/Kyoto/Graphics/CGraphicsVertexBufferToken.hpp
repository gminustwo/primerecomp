#pragma once

#include "Kyoto/Graphics/CGraphicsBufferToken.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CGraphicsVertexBufferToken;
class CInputStream;
class COutputStream;
class CVector3f;
namespace rstl {
template < typename T >
class memory_array;
}

typedef rstl::tracked_allocator< IAllocator::ECategory(6), IAllocator::EHint(0), 8 >
    TGraphicsAllocator;

// What a number of a vertex is for, and how it is stored. The values' names are guesses, those with
// numbers aren't known.
enum EVertexComponent : int {
  kVC_None = -1, kVC_Position, kVC_Normal, kVC_Tangent, kVC_3, kVC_4, kVC_TexCoord0, kVC_TexCoord1,
  kVC_TexCoord2, kVC_TexCoord3, kVC_Color0, kVC_10, kVC_11, kVC_12, kVC_13, kVC_14, kVC_Color1,
  kVC_16, kVC_17, kVC_18, kVC_19, kVC_20, kVC_21, kVC_22, kVC_23, kVC_24, kVC_25, kVC_26, kVC_27,
  kVC_28, kVC_29, kVC_30, kVC_31
};
enum EVertexDataFormat : int {
  kVDF_0, kVDF_1, kVDF_2, kVDF_3, kVDF_4, kVDF_5, kVDF_6, kVDF_7, kVDF_8, kVDF_9, kVDF_10, kVDF_11,
  kVDF_12, kVDF_13, kVDF_14, kVDF_15, kVDF_16, kVDF_17, kVDF_18, kVDF_19, kVDF_20, kVDF_Unorm8x4,
  kVDF_22, kVDF_23, kVDF_24, kVDF_25, kVDF_26, kVDF_27, kVDF_28, kVDF_Float2, kVDF_30, kVDF_31,
  kVDF_32, kVDF_33, kVDF_34, kVDF_35, kVDF_36, kVDF_Float3, kVDF_38, kVDF_39, kVDF_Float4
};
// Which components there are and where, as a number of the device.
enum TVertexInputMappingID : uint { kVIM_None = ~0u }; // compared without a sign

uint get_vertex_data_format_byte_size(EVertexDataFormat format);

// Where one component is in the buffers of a mesh.
struct SVertexDataComponent {
  SVertexDataComponent();
  SVertexDataComponent(uint buffer, uint offset, uint stride, EVertexDataFormat format,
                       EVertexComponent component);
  SVertexDataComponent(CInputStream& in);

  void PutTo(COutputStream& out) const;

  uint mBuffer;
  uint mOffset;
  uint mStride;
  EVertexDataFormat mFormat;
  EVertexComponent mComponent;
  bool mInstanced;
  uint mInstanceStepRate;
};
CHECK_SIZEOF(SVertexDataComponent, 0x1c);

typedef rstl::vector< SVertexDataComponent, TGraphicsAllocator > TVertexDataComponents;

// By buffer, then by component.
const bool compare_vertex_data_components(const SVertexDataComponent& a,
                                          const SVertexDataComponent& b);
// Whether they are in that order, those of one buffer with the same stride.
bool components_follow_interleaving_rule(const SVertexDataComponent* components, uint count);

struct SVertexBufferBindDesc {
  SVertexBufferBindDesc();
  SVertexBufferBindDesc(const CGraphicsBufferToken* buffer, TVertexInputMappingID inputMapping,
                        uint offset, uint stride);
  SVertexBufferBindDesc(const CGraphicsVertexBufferToken* buffer);
  SVertexBufferBindDesc(const CGraphicsVertexBufferToken* buffer,
                        TVertexInputMappingID inputMapping, uint offset, uint stride);

  const CGraphicsBufferToken* mBuffer; // one of the two
  const CGraphicsVertexBufferToken* mVertexBuffer;
  TVertexInputMappingID mInputMapping;
  uint mOffset;
  uint mStride;
};
CHECK_SIZEOF(SVertexBufferBindDesc, 0x20);

struct SVertexBufferBindLayout {
  SVertexBufferBindDesc mBuffers[2]; // the vertices, then the instances
};
CHECK_SIZEOF(SVertexBufferBindLayout, 0x40);

struct SVertexDataBuffer {
  SVertexDataBuffer(uint stride, EBufferType type, const rstl::auto_ptr< uchar >& data, uint size);

  uint x0_; // the stride or the buffer's number
  EBufferType mType;
  rstl::auto_ptr< uchar > mData;
  uint mSize;
};
CHECK_SIZEOF(SVertexDataBuffer, 0x20);

struct SBuildVertexBufferParams {
  // The values' names aren't known.
  enum ECPUAccess : int { kCA_0, kCA_1, kCA_2 };

  SBuildVertexBufferParams();

  void TakeOrAppendComponents(TVertexDataComponents&& components);

  TVertexDataComponents mComponents;
  rstl::vector< SVertexDataBuffer, TGraphicsAllocator > mBuffers;
  uint mVertexCount;
  uint x24_;
};
CHECK_SIZEOF(SBuildVertexBufferParams, 0x28);

// Puts components one after the other into the vertices of up to four buffers.
class CGraphicsVertexComponentCollector {
public:
  CGraphicsVertexComponentCollector(uint count);

  void ReserveComponents(uint count);
  void Add(EVertexComponent component, EVertexDataFormat format);
  void Add(uint buffer, EVertexComponent component, EVertexDataFormat format);
  void MarkInstanced(uint stepRate);
  SVertexDataComponent* ComponentByType(EVertexComponent component);
  TVertexInputMappingID ComputeVertexInputMappingID() const;
  // Sorts them and sets their strides.
  void Finalize();
  uint GetOffset(uint buffer) const;

  inline TVertexDataComponents& Components() { return mComponents; }
  inline const TVertexDataComponents& GetComponents() const { return mComponents; }
  inline uint GetBufferStride(uint buffer) const { return mOffsets[buffer]; } // when all are there; a guess

private:
  TVertexDataComponents mComponents;
  rstl::reserved_vector< uint, 4 > mOffsets;
};
CHECK_SIZEOF(CGraphicsVertexComponentCollector, 0x28);

// Memory of the graphics card for the vertices of a mesh.
class CGraphicsVertexBufferToken {
public:
  // The values' names are guesses.
  enum ELockType : int { kLT_Read, kLT_ReadNoFlush, kLT_WriteDiscard, kLT_WriteNoOverlap };

  CGraphicsVertexBufferToken();
  virtual ~CGraphicsVertexBufferToken();
  virtual uint GetBufferCount() const = 0;
  virtual uint GetBufferSize(uint buffer) const = 0;
  virtual void* LockBuffer(CGraphicsDeviceContext& context, uint buffer, ELockType type,
                           const SGraphicsBufferLockRange* range) = 0;
  virtual void UnlockBuffer(CGraphicsDeviceContext& context, uint buffer,
                            const SGraphicsBufferLockRange* range) = 0;
  virtual void ReplaceBuffer(SVertexDataBuffer& buffer) = 0;
  virtual bool ExtractPositionData(CGraphicsDeviceContext& context,
                                   rstl::memory_array< CVector3f >& positions) const = 0;
  virtual TVertexInputMappingID GetInputMapId() const = 0;

  // Null when it hasn't one.
  const SVertexDataComponent* GetComponent(EVertexComponent component) const;
  uint GetBufferStride(uint buffer) const;
  static uint GetStrideForBuffer(const TVertexDataComponents& components, uint buffer);
  inline const TVertexDataComponents& GetComponents() const { return mComponents; } // the name is a guess
  inline uint GetComponentMask() const { return mComponentMask; }
  inline uint GetVertexCount() const { return x18_; }

protected:
  // Adds them, or replaces those of the same kind.
  void AccumulateComponents(TVertexDataComponents& components);

  TVertexDataComponents mComponents;
  uint x18_;
  uint x1c_;
  uint mComponentMask;
};
CHECK_SIZEOF(CGraphicsVertexBufferToken, 0x28);

// Locks a buffer for as long as it lives.
class CScopedGraphicsVertexBufferLocker {
public:
  CScopedGraphicsVertexBufferLocker(CGraphicsDeviceContext& context,
                                    CGraphicsVertexBufferToken& token, uint buffer,
                                    CGraphicsVertexBufferToken::ELockType type,
                                    const SGraphicsBufferLockRange* range = nullptr);
  CScopedGraphicsVertexBufferLocker(CScopedGraphicsVertexBufferLocker&& other);
  ~CScopedGraphicsVertexBufferLocker();

  inline void* GetData() const { return mData; }

private:
  CGraphicsDeviceContext& mContext;
  CGraphicsVertexBufferToken& mToken;
  uint mBuffer;
  void* mData;
  rstl::optional_object< SGraphicsBufferLockRange > mRange;
};
CHECK_SIZEOF(CScopedGraphicsVertexBufferLocker, 0x30);
