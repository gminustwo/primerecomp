#include "Kyoto/Graphics/CCausticModelDataSource.hpp"

#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"

CCausticModelDataSourceInstance::TExternalDataList CCausticModelDataSourceInstance::sExternalDataList;

SCausticExternalData::SCausticExternalData()
: mAxisX(CVector3f::skZeroVector)
, mAxisY(CVector3f::skZeroVector)
, mOffset(0.f, 0.f)
, mBounds(CAABox::skInvertedBox)
, mColor(0.f, 0.f, 0.f, 1.f)
, mFadeX(0.f, 0.f, 0.f, 0.f)
, mFadeY(0.f, 0.f, 0.f, 0.f)
, mFadeZ(0.f, 0.f, 0.f, 0.f)
, mTexture(nullptr) {}

CCausticModelDataSource::CCausticModelDataSource(const rstl::vector< uint >& materials)
: CModelDataSource(CFourCC(skType)), mMaterials(materials) {}

CCausticModelDataSource::CCausticModelDataSource(CInputStream& in)
: CModelDataSource(CFourCC(skType)), mMaterials(in) {}

void CCausticModelDataSource::PutTo(COutputStream& out) const {
  CModelDataSource::PutTo(out);
  mMaterials.PutTo(out);
}

CModelDataSourceInstance* CCausticModelDataSource::BuildInstance() const {
  return NEW CCausticModelDataSourceInstance();
}

CCausticModelDataSource::~CCausticModelDataSource() {}

CCausticModelDataSourceInstance::CCausticModelDataSourceInstance()
: CModelDataSourceInstance(CFourCC(CCausticModelDataSource::skType)), mData(kMDI_CAUS) {}

CCausticModelDataSourceInstance::~CCausticModelDataSourceInstance() {}

void CCausticModelDataSourceInstance::AddExternalData(SCausticExternalData* data) {
  sExternalDataList.push_back(*data);
}

void CCausticModelDataSourceInstance::RemoveExternalData(SCausticExternalData* data) {
  sExternalDataList.remove(*data);
}

const SCausticExternalData*
CCausticModelDataSourceInstance::GetMostOverlappingExternalData(const CAABox& bounds) {
  const SCausticExternalData* most = nullptr;
  float mostVolume = 0.f;
  for (const SCausticExternalData* data = sExternalDataList.first(); data != nullptr;
       data = TExternalDataList::next(*data)) {
    if (data->mBounds.DoBoundsOverlap(bounds)) {
      const float volume = data->mBounds.GetBooleanIntersection(bounds).GetVolume();
      if (volume > mostVolume) {
        most = data;
        mostVolume = volume;
      }
    }
  }
  return most;
}

const SCausticExternalData*
CCausticModelDataSourceInstance::GetFirstOverlappingExternalData(const CAABox& bounds) {
  for (const SCausticExternalData* data = sExternalDataList.first(); data != nullptr;
       data = TExternalDataList::next(*data)) {
    if (data->mBounds.DoBoundsOverlap(bounds)) {
      return data;
    }
  }
  return nullptr;
}

CModelDataSourceInstance::TPasses CCausticModelDataSourceInstance::GetUsedPasses() const {
  TPasses passes;
  passes.Set(kP_FirstVisible, true);
  return passes;
}

void CCausticModelDataSourceInstance::Build(CModelDataSourceManager&,
                                            const rstl::rc_ptr< CModelDataSource >& source, TMaterials& materials) {
  const rstl::rc_ptr< CModelDataSource > kept = source;
  for (const uint material : static_cast< const CCausticModelDataSource& >(*kept).GetMaterials()) {
    materials[material].AddMaterialData(&mData);
  }
}

void CCausticModelDataSourceInstance::ResetToInitialState() {}

void CCausticModelDataSourceInstance::PreRenderForFirstVisible(const CScene& scene, IModelDataSourceOwner& owner) {
  CModelDataSourceInstance::PreRenderForFirstVisible(scene, owner);
  const CAABox bounds = owner.GetBounds();
  if (const SCausticExternalData* data = GetMostOverlappingExternalData(bounds)) {
    SCausticDataPOD& pod = mData.CausticData();
    pod.x0_ = CVector4f(data->mAxisX.GetX(), data->mAxisX.GetY(), data->mAxisX.GetZ(), data->mOffset.GetX());
    pod.x10_ = CVector4f(data->mAxisY.GetX(), data->mAxisY.GetY(), data->mAxisY.GetZ(), data->mOffset.GetY());
    pod.x20_ = CVector4f(data->mColor.GetRed(), data->mColor.GetGreen(), data->mColor.GetBlue(),
                         data->mColor.GetAlpha());
    pod.x30_ = data->mFadeX;
    pod.x40_ = data->mFadeY;
    pod.x50_ = data->mFadeZ;
    mData.SetTextureData(data->mTexture);
    owner.RemoveDataExclusion(TMaterialDataMask(mData.GetId()));
  } else {
    owner.AddDataExclusion(TMaterialDataMask(mData.GetId()));
  }
}
