#include "Kyoto/Graphics/NModelFormat.hpp"

#include "Kyoto/Graphics/CRenderModel.hpp"
#include "Kyoto/Graphics/NModelCustomData.hpp"
#include "Kyoto/Graphics/NModelDataSource.hpp"
#include "Kyoto/NAssetTypesList.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

namespace NModelFormat {
const uint skMetaDataVersion = 4;
const CFourCC k4CC_ModelAsset('C', 'M', 'D', 'L');
const CFourCC k4CC_ModelHeader('H', 'E', 'A', 'D');
const CFourCC k4CC_MaterialCache('M', 'T', 'R', 'L');
const CFourCC k4CC_MeshCache('M', 'E', 'S', 'H');
const CFourCC k4CC_VertexBufferMetaCache('V', 'B', 'U', 'F');
const CFourCC k4CC_IndexBufferMetaCache('I', 'B', 'U', 'F');
const CFourCC k4CC_GPUData('G', 'P', 'U', ' ');
const CFourCC k4CC_SkinnedModelAsset('S', 'M', 'D', 'L');
const CFourCC k4CC_SkinnedModelHeader('S', 'K', 'H', 'D');
const CFourCC k4CC_WorldModelAsset('W', 'M', 'D', 'L');
const CFourCC k4CC_WorldModelHeader('W', 'D', 'H', 'D');

bool is_mesh_class_unsorted(EMeshClass meshClass) { return meshClass == kMC_Opaque || meshClass == kMC_Masked; }

bool is_mesh_class_sorted(EMeshClass meshClass) {
  return meshClass == kMC_Transparent || meshClass == kMC_Additive;
}

uint QueryModelReaderVersion(uint type) { return NAssetTypesList::query_asset_type_info_by_type(type)->mVersion; }

uint QueryModelWriterVersion(uint type) { return NAssetTypesList::query_asset_type_info_by_type(type)->mWriterVersion; }

CObjectTag build_model_tag(const CObjectId& id, const CObjectId& requester) {
  return CObjectTag('CMDL', id, requester, nullptr);
}

CObjectTag build_skinned_model_tag(const CObjectId& id, const CObjectId& requester) {
  return CObjectTag('SMDL', id, requester, nullptr);
}

CObjectTag build_world_model_tag(const CObjectId& id, const CObjectId& requester) {
  return CObjectTag('WMDL', id, requester, nullptr);
}

SModelHeader::SModelHeader() : x0_(0), mBounds(CAABox::skInvertedBox) {}

SModelHeader::SModelHeader(CInputStream& in) : x0_(in.ReadUint32()), mBounds(in) {
  const int count = in.ReadInt32();
  mDataSources.reserve(count);
  for (int i = 0; i < count; ++i) {
    const CFourCC type(in);
    mDataSources.push_back(rstl::rc_ptr< CModelDataSource >(NModelDataSource::load_data_source(type, in)));
  }
  if (in.ReadBool()) {
    mCustomData = NModelCustomData::load_custom_data(in);
  }
}

SModelHeader::~SModelHeader() {}

void SModelHeader::PutTo(COutputStream& out) const {
  out.WriteUint32(x0_);
  mBounds.PutTo(out);
  out.WriteInt32(mDataSources.size());
  for (int i = 0; i < mDataSources.size(); ++i) {
    mDataSources[i]->PutTo(out);
  }
  out.WriteBool(mCustomData.get() != nullptr);
  if (mCustomData.get() != nullptr) {
    mCustomData->PutTo(out);
  }
}

SSkinnedModelHeader::SSkinnedModelHeader(uint x0, uint boneCount, uint x8)
: x0_(x0), mBoneCount(boneCount), x8_(x8) {}

SSkinnedModelHeader::SSkinnedModelHeader(CInputStream& in)
: x0_(in.ReadUint32())
, mBoneCount(in.ReadUint32())
, x8_(in.ReadUint32())
, mSwitchedMeshes(in)
, mMeshStates(in) {}

void SSkinnedModelHeader::PutTo(COutputStream& out) const {
  out.WriteUint32(x0_);
  out.WriteUint32(mBoneCount);
  out.WriteUint32(x8_);
  mSwitchedMeshes.PutTo(out);
  mMeshStates.PutTo(out);
}

SWorldModelHeader::SWorldModelHeader(uchar x0) : x0_(x0) {}

SWorldModelHeader::SWorldModelHeader(CInputStream& in) : x0_(in.ReadUint8()) {}

void SWorldModelHeader::PutTo(COutputStream& out) const { out.WriteUint8(x0_); }

SReadBufferInfo::SReadBufferInfo(uint size, uint offset) : mSize(size), mOffset(offset) {}

SReadBufferInfo::SReadBufferInfo(CInputStream& in) : mSize(in.ReadUint32()), mOffset(in.ReadUint32()) {}

void SReadBufferInfo::PutTo(COutputStream& out) const {
  out.WriteUint32(mSize);
  out.WriteUint32(mOffset);
}

SBufferInfo::SBufferInfo(uint read, uint offset, uint compressedSize, uint size)
: mRead(read), mOffset(offset), mCompressedSize(compressedSize), mSize(size) {}

SBufferInfo::SBufferInfo(CInputStream& in)
: mRead(in.ReadUint32()), mOffset(in.ReadUint32()), mCompressedSize(in.ReadUint32()), mSize(in.ReadUint32()) {}

void SBufferInfo::PutTo(COutputStream& out) const {
  out.WriteUint32(mRead);
  out.WriteUint32(mOffset);
  out.WriteUint32(mCompressedSize);
  out.WriteUint32(mSize);
}

SMetaData::SMetaData() : mVersion(skMetaDataVersion), mHeadSize(0) {}

SMetaData::SMetaData(CInputStream& in)
: mVersion(in.ReadUint32())
, mHeadSize(in.ReadUint32())
, mReads(in)
, mVertexBuffers(in)
, mIndexBuffers(in) {}

void SMetaData::PutTo(COutputStream& out) const {
  out.WriteUint32(mVersion);
  out.WriteUint32(mHeadSize);
  mReads.PutTo(out);
  coutput_stream_helper(mVertexBuffers, out);
  coutput_stream_helper(mIndexBuffers, out);
}
} // namespace NModelFormat
