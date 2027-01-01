#include "Kyoto/Graphics/CVertAnimModelDataSource.hpp"

#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Graphics/ModelDataSourceInstanceCommands.hpp"

static void serialize_vert_anim(NRenderInstanced::CSerializationInfo& info, const void* context) {
  static_cast< const CVertAnimModelDataSourceInstance* >(context)->SerializeInstanceData(info);
}

CVertAnimModelDataSource::CVertAnimModelDataSource(rstl::vector< NVertAnimUtil::SClipRange >&& clips)
: CModelDataSource(CFourCC(skType)), mClipRanges(rstl::move(clips)) {}

CVertAnimModelDataSource::CVertAnimModelDataSource(CInputStream& in)
: CModelDataSource(CFourCC(skType)), mClipRanges(in) {}

CVertAnimModelDataSource::~CVertAnimModelDataSource() {}

void CVertAnimModelDataSource::PutTo(COutputStream& out) const {
  CModelDataSource::PutTo(out);
  mClipRanges.PutTo(out);
}

CModelDataSourceInstance* CVertAnimModelDataSource::BuildInstance() const {
  return NEW CVertAnimModelDataSourceInstance();
}

const rstl::vector< NVertAnimUtil::SClipRange >& CVertAnimModelDataSource::GetClipRanges() const {
  return mClipRanges;
}

CVertAnimModelDataSourceInstance::CVertAnimModelDataSourceInstance()
: CModelDataSourceInstance(CFourCC(CVertAnimModelDataSource::skType)), mCoord(kMDI_VANF, 0.f) {}

CVertAnimModelDataSourceInstance::~CVertAnimModelDataSourceInstance() {}

CModelDataSourceInstance::TPasses CVertAnimModelDataSourceInstance::GetUsedPasses() const { return TPasses(); }

void CVertAnimModelDataSourceInstance::Build(CModelDataSourceManager&,
                                             const rstl::rc_ptr< CModelDataSource >& source, TMaterials& materials) {
  mSource = source;
  for (CMeshMaterialInstanceDataFramework& material : materials) {
    material.AddMaterialData(&mCoord);
  }
}

void CVertAnimModelDataSourceInstance::ResetToInitialState() { mCoord.SetValue(0.f); }

void CVertAnimModelDataSourceInstance::RegisterInstancingData(
    NRenderInstanced::CInstancingRegistration& registration) {
  registration.AddComponentRegistration(
      NRenderInstanced::kIBT_Model,
      {NRenderInstanced::SInstancingComponent(kVC_14, NRenderInstanced::TComponentMask(0xc),
                                              NRenderInstanced::kCF_8Bit)},
      &mSlot);
  registration.AddSerializationFunction(serialize_vert_anim, this);
}

void CVertAnimModelDataSourceInstance::ProcessCommand(const IModelDataSourceInstanceCommand& command) {
  typedef NVertAnimModelDataSourceInstanceCommands::CSetCoordCommand TCommand;
  if (command.GetCommandType() == CFourCC(uint(TCommand::kCommandType))) {
    mCoord.SetValue(static_cast< const TCommand& >(command).mValue);
  }
}

void CVertAnimModelDataSourceInstance::SetVertAnimCoord(float coord) { mCoord.SetValue(coord); }

void CVertAnimModelDataSourceInstance::SerializeInstanceData(NRenderInstanced::CSerializationInfo& info) const {
  const float coord = 0.f - mCoord.GetValue() >= 0.f ? 0.f : mCoord.GetValue();
  const int value = int(coord + -1.f >= 0.f ? 65535.f : coord * 65535.f);
  uchar* const data = info.BufferDataBytes(mSlot);
  // Two of the component's four bytes, the high one first.
  data[2] = uchar(value >> 8);
  data[3] = uchar(value);
}
