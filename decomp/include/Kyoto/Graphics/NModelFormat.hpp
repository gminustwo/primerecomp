#pragma once

#include "Kyoto/CFourCC.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/Graphics/CModelDataSource.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "rstl/bit_vector.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;
class IModelCustomData;

// The files of models. The names of the fields are guesses.
namespace NModelFormat {
extern const uint skMetaDataVersion;
extern const CFourCC k4CC_ModelAsset;
extern const CFourCC k4CC_ModelHeader;
extern const CFourCC k4CC_MaterialCache;
extern const CFourCC k4CC_MeshCache;
extern const CFourCC k4CC_VertexBufferMetaCache;
extern const CFourCC k4CC_IndexBufferMetaCache;
extern const CFourCC k4CC_GPUData;
extern const CFourCC k4CC_SkinnedModelAsset;
extern const CFourCC k4CC_SkinnedModelHeader;
extern const CFourCC k4CC_WorldModelAsset;
extern const CFourCC k4CC_WorldModelHeader;

// How a mesh is drawn; the names are guesses.
enum EMeshClass { kMC_Opaque, kMC_Transparent, kMC_Masked, kMC_Additive, kMC_Invalid = -1 };

bool is_mesh_class_unsorted(EMeshClass meshClass);
bool is_mesh_class_sorted(EMeshClass meshClass);

uint QueryModelReaderVersion(uint type);
uint QueryModelWriterVersion(uint type);

CObjectTag build_model_tag(const CObjectId& id, const CObjectId& requester);
CObjectTag build_skinned_model_tag(const CObjectId& id, const CObjectId& requester);
CObjectTag build_world_model_tag(const CObjectId& id, const CObjectId& requester);

struct SModelHeader {
  SModelHeader();
  SModelHeader(CInputStream& in);
  ~SModelHeader();
  void PutTo(COutputStream& out) const;

  uint x0_;
  CAABox mBounds;
  rstl::vector< rstl::rc_ptr< CModelDataSource > > mDataSources;
  rstl::single_ptr< IModelCustomData > mCustomData;
};
CHECK_SIZEOF(SModelHeader, 0x38);

struct SSkinnedModelHeader {
  SSkinnedModelHeader(uint x0, uint boneCount, uint x8);
  SSkinnedModelHeader(CInputStream& in);
  void PutTo(COutputStream& out) const;

  uint x0_;
  uint mBoneCount;
  uint x8_;
  rstl::bit_vector< rstl::vector< uint > > mSwitchedMeshes; // those that aren't always drawn
  rstl::vector< uchar > mMeshStates;                        // the bit of each
};
CHECK_SIZEOF(SSkinnedModelHeader, 0x38);

struct SWorldModelHeader {
  SWorldModelHeader(uchar x0);
  SWorldModelHeader(CInputStream& in);
  void PutTo(COutputStream& out) const;

  uchar x0_;
};
CHECK_SIZEOF(SWorldModelHeader, 0x1);

// A part of the file to read.
struct SReadBufferInfo {
  SReadBufferInfo(uint size, uint offset);
  SReadBufferInfo(CInputStream& in);
  void PutTo(COutputStream& out) const;

  uint mSize;
  uint mOffset;
};
CHECK_SIZEOF(SReadBufferInfo, 0x8);

// A compressed buffer in one of those parts.
struct SBufferInfo {
  SBufferInfo(uint read, uint offset, uint compressedSize, uint size);
  SBufferInfo(CInputStream& in);
  void PutTo(COutputStream& out) const;

  uint mRead;
  uint mOffset;
  uint mCompressedSize;
  uint mSize;
};
CHECK_SIZEOF(SBufferInfo, 0x10);

struct SMetaData {
  SMetaData();
  SMetaData(CInputStream& in);
  void PutTo(COutputStream& out) const;

  uint mVersion;
  uint mHeadSize; // of the part that is read first
  rstl::vector< SReadBufferInfo > mReads;
  rstl::vector< SBufferInfo > mVertexBuffers;
  rstl::vector< SBufferInfo > mIndexBuffers;
};
CHECK_SIZEOF(SMetaData, 0x38);
} // namespace NModelFormat
