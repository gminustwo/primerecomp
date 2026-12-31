#include "Kyoto/Graphics/CModelAnimUvDataSource.hpp"

#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Graphics/ModelDataSourceInstanceCommands.hpp"
#include "rstl/ncrc_ptr.hpp"

using namespace NModelAnimUvDataSourceInstanceCommands;

const CFourCC CModelAnimUvDataSource::skType(0x56554e41);

typedef rstl::tracked_allocator< IAllocator::ECategory(4), IAllocator::EHint(0), 8 > TEvalAllocator;

SModelAnimatedUVData::SModelAnimatedUVData() {}

SModelAnimatedUVData::SModelAnimatedUVData(CInputStream& in)
: mSystem(rstl::allocate_ncrc_ptr< CEvalSystem >(TEvalAllocator(), in)), mEvals(in), mTransforms(in), mMeshes(in), mFlags(in) {}

void SModelAnimatedUVData::PutTo(COutputStream& out) const {
  // The game forgets mSystem.
  mEvals.PutTo(out);
  mTransforms.PutTo(out);
  mMeshes.PutTo(out);
  mFlags.PutTo(out);
}

CModelAnimUvDataSource::CModelAnimUvDataSource(const SModelAnimatedUVData& data)
: CModelDataSource(CFourCC(0x56554e41)), mData(data) {}

SModelAnimatedUVData::SModelAnimatedUVData(const SModelAnimatedUVData& other) = default;

CModelAnimUvDataSource::CModelAnimUvDataSource(CInputStream& in) : CModelDataSource(CFourCC(0x56554e41)), mData(in) {}

CModelAnimUvDataSource::~CModelAnimUvDataSource() {}

void CModelAnimUvDataSource::PutTo(COutputStream& out) const {
  CModelDataSource::PutTo(out);
  mData.PutTo(out);
}

CModelDataSourceInstance* CModelAnimUvDataSource::BuildInstance() const { return NEW CModelAnimUvDataSourceInstance(); }

CModelAnimUvDataSourceInstance::CModelAnimUvDataSourceInstance()
: CModelDataSourceInstance(CFourCC(0x56554e41)), mRate(1.f) {}

CModelAnimUvDataSourceInstance::~CModelAnimUvDataSourceInstance() {}

CModelDataSourceInstance::TPasses CModelAnimUvDataSourceInstance::GetUsedPasses() const {
  TPasses passes;
  passes.Set(kP_Simulate, true);
  return passes;
}

CModelDataSourceInstance::TTraits CModelAnimUvDataSourceInstance::GetUsedTraits() const {
  return TTraits(AllowInstancing() ? 0 : 1);
}

bool CModelAnimUvDataSourceInstance::AllowInstancing() const { return GetData().mFlags.Has(SModelAnimatedUVData::kF_SimpleTransU); }

void CModelAnimUvDataSourceInstance::Build(CModelDataSourceManager&, const rstl::rc_ptr< CModelDataSource >& source,
                                           TMaterials& materials) {
  mSource = source;
  const SModelAnimatedUVData& data = GetData();
  mSystem.Init(data.mSystem);
  mUvs.resize(ulong(long(data.mTransforms.size())),
              CAnimatedUVMaterialData(kMDI_AUXF, AllowInstancing() ? CAnimatedUVMaterialData::kM_SimpleTransU
                                                                    : CAnimatedUVMaterialData::kM_General));
  for (int i = 0; i < materials.size(); ++i) {
    const uchar which = data.mMeshes[i];
    if (which != 0xff) {
      materials[i].AddMaterialData(&mUvs[which]);
    }
  }
}

void CModelAnimUvDataSourceInstance::ResetToInitialState() {}

static void SerializeInstance(NRenderInstanced::CSerializationInfo& info, const void* context) {
  static_cast< const CModelAnimUvDataSourceInstance* >(context)->SerializeInstanceData(info);
}

void CModelAnimUvDataSourceInstance::RegisterInstancingData(NRenderInstanced::CInstancingRegistration& registration) {
  if (AllowInstancing()) {
    const NRenderInstanced::SInstancingComponent component(
        EVertexComponent(0x16), NRenderInstanced::skMask_W, NRenderInstanced::kCF_Float);
    registration.AddComponentRegistration(
        NRenderInstanced::EInstanceBufferType(0),
        rstl::memory_array< const NRenderInstanced::SInstancingComponent >(&component, 1), &mSlot);
    registration.AddSerializationFunction(SerializeInstance, this);
  }
}

void CModelAnimUvDataSourceInstance::ProcessCommand(const IModelDataSourceInstanceCommand& command) {
  switch (command.GetCommandType().GetValue()) {
  case CSetAnimUvTimeCommand::kCommandType:
    SetAnimUvTime(static_cast< const CSetAnimUvTimeCommand& >(command).mValue);
    break;
  case CSetAnimUvRateCommand::kCommandType:
    SetAnimUvRate(static_cast< const CSetAnimUvRateCommand& >(command).mValue);
    break;
  case CSetAnimUvPhaseCommand::kCommandType:
    SetAnimUvPhase(static_cast< const CSetAnimUvPhaseCommand& >(command).mValue);
    break;
  }
}

bool CModelAnimUvDataSourceInstance::SetAnimUvTime(float time) {
  if (mSystem.SetTime(time)) {
    ProcessEvalTransforms();
    return true;
  }
  return false;
}

bool CModelAnimUvDataSourceInstance::SetAnimUvRate(float rate) {
  mRate = rate;
  return true;
}

bool CModelAnimUvDataSourceInstance::SetAnimUvPhase(float phase) {
  if (mSystem.SetPhase(phase)) {
    ProcessEvalTransforms();
    return true;
  }
  return false;
}

void CModelAnimUvDataSourceInstance::Simulate(IModelDataSourceOwner&, float dt) {
  mSystem.Update(mRate * dt);
  ProcessEvalTransforms();
}

void CModelAnimUvDataSourceInstance::ProcessEvalTransforms() {
  const SModelAnimatedUVData& data = GetData();
  for (int i = 0; i < data.mTransforms.size(); ++i) {
    const CVector4i& evals = data.mTransforms[i];
    CAnimatedUVMaterialData& uv = mUvs[i];
    BuildAnimatedUvTransform(mSystem.GetContext(), data.mEvals, evals.GetX(), uv.Transform(0));
    BuildAnimatedUvTransform(mSystem.GetContext(), data.mEvals, evals.GetY(), uv.Transform(1));
    BuildAnimatedUvTransform(mSystem.GetContext(), data.mEvals, evals.GetZ(), uv.Transform(2));
  }
}

float CModelAnimUvDataSourceInstance::GetSimpleUTranslation() const { return mUvs[0].GetTransform(0).GetUTranslation(); }

void CModelAnimUvDataSourceInstance::BuildAnimatedUvTransform(CEvalDataContext* context,
                                                              const rstl::vector< CEvalId >& evals, int which,
                                                              SAnimUvTransform& transform) {
  const CEvalId& id = evals[which];
  CEvalId::sEvalSet[id.mType](id.mIdx, context, &transform);
}

void CModelAnimUvDataSourceInstance::SerializeInstanceData(NRenderInstanced::CSerializationInfo& info) const {
  float* const out = reinterpret_cast< float* >(info.BufferDataBytes(mSlot));
  out[3] = GetSimpleUTranslation();
}
