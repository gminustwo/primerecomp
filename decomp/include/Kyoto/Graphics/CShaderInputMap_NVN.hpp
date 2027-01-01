#pragma once

#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/SShaderVertexLayout.hpp"
#include "Kyoto/Threads/CReaderWriterLock.hpp"
#include "nvn/nvn.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/owned_memory.hpp"
#include "rstl/pair.hpp"
#include "rstl/reference_allocator.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Whose buffers an input comes from. The names are guesses.
enum EVertexBufferKind : uchar { kVBK_Vertices, kVBK_Instances };

typedef rstl::enum_bit_field< EVertexComponent, uint, EVertexComponent(32) > TVertexComponents;

// Which components a shader wants, as a number of the device.
enum TShaderInputMappingID : uint { kSIM_None = ~0u };

// How NVN reads the vertices of one kind for one kind of shader. All of it is in one block of
// memory. The fields' names are guesses.
struct SFetchDataDesc {
  template < typename T >
  using TArray =
      rstl::vector< T, rstl::reference_allocator< rstl::owned_memory_arena_allocator > >;

  SFetchDataDesc();

  rstl::owned_memory_arena_allocator mMemory;
  TArray< NVNvertexAttribState > mAttribs; // by location
  TArray< NVNvertexStreamState > mStreams;
  TArray< EVertexBufferKind > mStreamKinds;
  TArray< uchar > mStreamBuffers; // which of the buffers of that kind
};
CHECK_SIZEOF(SFetchDataDesc, 0x80);

// Numbers for the kinds of vertices and shaders there are, and how to fetch one for the other.
class CShaderInputMap_NVN {
public:
  static const uint kMaxInputs = 29;

  struct SShaderInput {
    EVertexComponent mComponent;
    int mLocation;
  };
  CHECK_SIZEOF(SShaderInput, 0x8);

  struct SVertexInput {
    EVertexComponent mComponent;
    EVertexBufferKind mKind;
    uint mBuffer;
    uint mOffset;
    uint mStride;
    uint mFormat; // NVN's
    uint mStepRate;
  };
  CHECK_SIZEOF(SVertexInput, 0x1c);

  struct SShaderInputDesc {
    inline SShaderInputDesc() : mMaxLocation(0) {}

    TVertexComponents mComponents;
    rstl::single_ptr< SShaderInput > mInputs;
    int mMaxLocation;
  };
  CHECK_SIZEOF(SShaderInputDesc, 0x18);

  struct SVertexInputDesc {
    SVertexInputDesc();
    ~SVertexInputDesc();
    SVertexInputDesc(SVertexInputDesc&&) = default;

    TVertexComponents mComponents;
    rstl::single_ptr< SVertexInput > mInputs;
    uint mCount;
  };
  CHECK_SIZEOF(SVertexInputDesc, 0x18);

  CShaderInputMap_NVN();
  ~CShaderInputMap_NVN();

  TShaderInputMappingID MapIdForShader(const SShaderVertexLayoutEntry* entries, uint count);
  TVertexInputMappingID MapIdForComponents(const SVertexDataComponent* components, uint count);
  // For drawing instances. None when both have some component.
  TVertexInputMappingID MapIdForMergedVertexBuffers(TVertexInputMappingID vertices,
                                                    TVertexInputMappingID instances);
  // Null when the vertices lack something the shader wants.
  const SFetchDataDesc* FindOrBuildShaderFetchData(TShaderInputMappingID shader,
                                                   TVertexInputMappingID vertices);

private:
  static const long kGrowBy = 16;

  typedef rstl::pair< TVertexInputMappingID, TVertexInputMappingID > TMergedKey;
  typedef rstl::pair< TShaderInputMappingID, TVertexInputMappingID > TFetchKey;

  static bool CompareShaderInputs(const SShaderInput& a, const SShaderInput& b);
  static bool CompareVertexInputs(const SVertexInput& a, const SVertexInput& b);
  static bool EquateShaderInputs(const SShaderInput* a, const SShaderInput* b, uint count);
  static bool EquateVertexInputs(const SVertexInput* a, const SVertexInput* b, uint count);

  TShaderInputMappingID MapIdForShaderDesc(TVertexComponents components,
                                           const SShaderInput* inputs, uint count,
                                           int maxLocation);
  TVertexInputMappingID MapIdForVertexDesc(TVertexComponents components,
                                           const SVertexInput* inputs, uint count);
  // -1 when it isn't there yet.
  uint FindShaderInputDesc(TVertexComponents components, const SShaderInput* inputs,
                           uint count) const;
  uint FindVertexInputDesc(TVertexComponents components, const SVertexInput* inputs,
                           uint count) const;

  rstl::vector< SShaderInputDesc, TGraphicsAllocator > mShaderInputs;
  rstl::vector< SVertexInputDesc, TGraphicsAllocator > mVertexInputs;
  rstl::key_value_vector< TMergedKey, TVertexInputMappingID, rstl::less< TMergedKey >,
                          TGraphicsAllocator >
      mMerged;
  rstl::key_value_vector< TFetchKey, rstl::auto_ptr< SFetchDataDesc >, rstl::less< TFetchKey >,
                          TGraphicsAllocator >
      mFetchData;
  mutable CReaderWriterLock mLock;
  CReaderWriterLock mMergedLock;
};
CHECK_SIZEOF(CShaderInputMap_NVN, 0xd0);

// What one context looked up already, so that it needs no lock.
class CShaderInputMapLocal_NVN {
public:
  CShaderInputMapLocal_NVN();
  ~CShaderInputMapLocal_NVN();

  TVertexInputMappingID MapIdForMergedVertexBuffers(CShaderInputMap_NVN& map,
                                                    TVertexInputMappingID vertices,
                                                    TVertexInputMappingID instances);
  const SFetchDataDesc* FindOrBuildShaderFetchData(CShaderInputMap_NVN& map,
                                                   TShaderInputMappingID shader,
                                                   TVertexInputMappingID vertices);

private:
  typedef rstl::pair< TVertexInputMappingID, TVertexInputMappingID > TMergedKey;
  typedef rstl::pair< TShaderInputMappingID, TVertexInputMappingID > TFetchKey;

  TFetchKey mLastKey;
  const SFetchDataDesc* mLast;
  rstl::key_value_vector< TMergedKey, TVertexInputMappingID > mMerged;
  rstl::key_value_vector< TFetchKey, const SFetchDataDesc* > mFetchData;
};
CHECK_SIZEOF(CShaderInputMapLocal_NVN, 0x60);
