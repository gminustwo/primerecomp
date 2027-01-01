#include "Kyoto/Graphics/CSkinnedModelAnimUvDataSource.hpp"

#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Math/CTransform4f.hpp"

const CFourCC CSkinnedModelAnimUvDataSource::skType(0x56554153);

SSkinnedModelAnimatedUVData::SSkinnedModelAnimatedUVData() : mAnimatedMeshCount(0) {}

SSkinnedModelAnimatedUVData::SSkinnedModelAnimatedUVData(CInputStream& in)
: mAnimatedMeshes(in), mFlags(in), mIndices(in), mAnimatedMeshCount(0) {
  for (int i = 0; i < mAnimatedMeshes.size(); ++i) {
    if (mAnimatedMeshes[i] != 0) {
      ++mAnimatedMeshCount;
    }
  }
}

void SSkinnedModelAnimatedUVData::PutTo(COutputStream& out) const {
  // The game forgets mAnimatedMeshes.
  mFlags.PutTo(out);
  mIndices.PutTo(out);
}

int SSkinnedModelAnimatedUVData::AttributeCount(const TFlags& flags) {
  int count = 0;
  for (int i = 0; i < kF_Last; ++i) {
    if (flags.Has(EFlag(i))) {
      ++count;
    }
  }
  return count;
}

CSkinnedModelAnimUvDataSource::CSkinnedModelAnimUvDataSource(const SSkinnedModelAnimatedUVData& data)
: CModelDataSource(CFourCC(0x56554153)), mData(data) {}

SSkinnedModelAnimatedUVData::SSkinnedModelAnimatedUVData(const SSkinnedModelAnimatedUVData& other) = default;

CSkinnedModelAnimUvDataSource::CSkinnedModelAnimUvDataSource(CInputStream& in)
: CModelDataSource(CFourCC(0x56554153)), mData(in) {}

CSkinnedModelAnimUvDataSource::~CSkinnedModelAnimUvDataSource() {}

void CSkinnedModelAnimUvDataSource::PutTo(COutputStream& out) const {
  CModelDataSource::PutTo(out);
  mData.PutTo(out);
}

CModelDataSourceInstance* CSkinnedModelAnimUvDataSource::BuildInstance() const {
  return NEW CSkinnedModelAnimUvDataSourceInstance();
}

CSkinnedModelAnimUvDataSourceInstance::CSkinnedModelAnimUvDataSourceInstance()
: CModelDataSourceInstance(CFourCC(0x56554153)), x228_(-1) {}

CSkinnedModelAnimUvDataSourceInstance::~CSkinnedModelAnimUvDataSourceInstance() {}

CModelDataSourceInstance::TPasses CSkinnedModelAnimUvDataSourceInstance::GetUsedPasses() const {
  TPasses passes;
  passes.Set(kP_Simulate, true);
  return passes;
}

CModelDataSourceInstance::TTraits CSkinnedModelAnimUvDataSourceInstance::GetUsedTraits() const {
  return TTraits(1);
}

void CSkinnedModelAnimUvDataSourceInstance::Build(CModelDataSourceManager&,
                                                  const rstl::rc_ptr< CModelDataSource >& source,
                                                  TMaterials& materials) {
  mSource = source;
  const SSkinnedModelAnimatedUVData& data = GetData();
  mUvs.resize(ulong(uint(data.mAnimatedMeshCount)),
              CAnimatedUVMaterialData(kMDI_AUXF, CAnimatedUVMaterialData::kM_General));
  uint next = 0;
  for (int i = 0; i < materials.size(); ++i) {
    if (data.mAnimatedMeshes[i] != 0) {
      materials[i].AddMaterialData(&mUvs[next]);
      ++next;
    }
  }
}

void CSkinnedModelAnimUvDataSourceInstance::ResetToInitialState() {
  for (CAnimatedUVMaterialData& uv : mUvs) {
    uv = CAnimatedUVMaterialData(kMDI_AUXF, CAnimatedUVMaterialData::kM_General);
  }
}

void CSkinnedModelAnimUvDataSourceInstance::Simulate(IModelDataSourceOwner&, float) { ProcessTransforms(); }

void CSkinnedModelAnimUvDataSourceInstance::ProcessTransforms() {
  const SSkinnedModelAnimatedUVData& data = GetData();
  uint next = 0;
  uint flag = 0;
  uint index = 0;
  for (int i = 0; i < data.mAnimatedMeshes.size(); ++i) {
    if (data.mAnimatedMeshes[i] != 0) {
      CAnimatedUVMaterialData& uv = mUvs[next];
      ++next;
      for (int j = 0; j < CAnimatedUVMaterialData::kTransforms; ++j) {
        const SSkinnedModelAnimatedUVData::TFlags& flags = data.mFlags[flag];
        ++flag;
        if (flags.GetBits() != 0) {
          BuildAnimatedUvTransform(flags, index, data.mIndices, uv.Transform(j));
        }
      }
    }
  }
}

void CSkinnedModelAnimUvDataSourceInstance::SetAnimRenderData(const CAnimRenderDataRef& data) { mAnimData = data; }

void CSkinnedModelAnimUvDataSourceInstance::BuildAnimatedUvTransform(
    const SSkinnedModelAnimatedUVData::TFlags& flags, uint& index, const rstl::vector< uchar >& indices,
    SAnimUvTransform& transform) {
  float offsetU = 0.f;
  float offsetV = 0.f;
  float scaleU = 1.f;
  float scaleV = 1.f;
  float rotation = 0.f;
  if (mAnimData.Get() != nullptr) {
    if (flags.Has(SSkinnedModelAnimatedUVData::kF_OffsetU)) {
      offsetU = mAnimData.Get()->GetFloats()[indices[index]];
      ++index;
    }
    if (flags.Has(SSkinnedModelAnimatedUVData::kF_OffsetV)) {
      offsetV = mAnimData.Get()->GetFloats()[indices[index]];
      ++index;
    }
    if (flags.Has(SSkinnedModelAnimatedUVData::kF_ScaleU)) {
      scaleU = mAnimData.Get()->GetFloats()[indices[index]];
      ++index;
    }
    if (flags.Has(SSkinnedModelAnimatedUVData::kF_ScaleV)) {
      scaleV = mAnimData.Get()->GetFloats()[indices[index]];
      ++index;
    }
    if (flags.Has(SSkinnedModelAnimatedUVData::kF_Rotation)) {
      rotation = mAnimData.Get()->GetFloats()[indices[index]];
      ++index;
    }
  }
  CTransform4f::TextureTransform2x4(&transform.m[0][0], offsetU, offsetV, scaleU, scaleV, rotation);
}
