#include "Kyoto/Graphics/CModelDataSourceStorage.hpp"

#include "Kyoto/Graphics/CRenderModel.hpp"
#include "Kyoto/Graphics/ModelDataSourceInstanceCommands.hpp"

CModelDataSourceStorage::CModelDataSourceStorage() {}

CModelDataSourceStorage::~CModelDataSourceStorage() {}

CModelDataSourceStorage::CModelDataSourceStorage(CModelDataSourceStorage&& other) = default;

CModelDataSourceStorage& CModelDataSourceStorage::operator=(CModelDataSourceStorage&& other) = default;

void CModelDataSourceStorage::AddDataExclusion(TMaterialDataMask excluded) {
  if (mExcluded.HasAll(excluded)) {
    return;
  }
  mExcluded.Add(excluded);
  for (CMeshMaterialInstanceData& data : mMeshMaterialData) {
    TMaterialDataMask mask = data.ExclusionMask();
    mask.Add(excluded);
    data.SetExclusionMask(mask);
  }
}

void CModelDataSourceStorage::RemoveDataExclusion(TMaterialDataMask excluded) {
  if (!mExcluded.HasAny(excluded)) {
    return;
  }
  mExcluded.Remove(excluded);
  for (CMeshMaterialInstanceData& data : mMeshMaterialData) {
    TMaterialDataMask mask = data.ExclusionMask();
    mask.Remove(excluded);
    data.SetExclusionMask(mask);
  }
}

void CModelDataSourceStorage::Rebuild(CModelDataSourceManager& manager, const CRenderModel& model,
                                      CModelDataSourceInstance::TMaterials& materials) {
  Destroy();
  const rstl::vector< rstl::rc_ptr< CModelDataSource > >& sources = model.GetDataSources();
  mInstances.reserve(uint(sources.size()));
  mSimulated.reserve(uint(sources.size()));
  mForFirstVisible.reserve(uint(sources.size()));
  mForContext.reserve(uint(sources.size()));
  for (const rstl::rc_ptr< CModelDataSource >& source : sources) {
    CModelDataSourceInstance* const instance = source->BuildInstance();
    instance->Build(manager, source, materials);
    if (instance->GetUsedPasses().Has(CModelDataSourceInstance::kP_Simulate)) {
      mSimulated.push_back(instance);
    }
    if (instance->GetUsedPasses().Has(CModelDataSourceInstance::kP_FirstVisible)) {
      mForFirstVisible.push_back(instance);
    }
    if (instance->GetUsedPasses().Has(CModelDataSourceInstance::kP_Context)) {
      mForContext.push_back(instance);
    }
    mInstances.push_back(rstl::single_ptr< CModelDataSourceInstance >(instance));
  }

  uint total = 0;
  for (int i = 0; i < materials.size(); ++i) {
    total += uint(materials[i].GetMaterialData().size());
  }
  mMaterialData.reserve(total);
  for (int i = 0; i < materials.size(); ++i) {
    for (int j = 0; j < materials[i].GetMaterialData().size(); ++j) {
      mMaterialData.push_back(materials[i].GetMaterialData()[j]);
    }
  }

  mMeshMaterialData.reserve(uint(materials.size()));
  int first = 0;
  for (int i = 0; i < materials.size(); ++i) {
    const int count = materials[i].GetMaterialData().size();
    if (count == 0) {
      mMeshMaterialData.push_back(CMeshMaterialInstanceData());
    } else {
      mMeshMaterialData.push_back(CMeshMaterialInstanceData(&mMaterialData, ushort(first), ushort(count)));
      first += count;
    }
  }
  if (!mExcluded.IsEmpty()) {
    for (CMeshMaterialInstanceData& data : mMeshMaterialData) {
      TMaterialDataMask mask = data.ExclusionMask();
      mask.Add(mExcluded);
      data.SetExclusionMask(mask);
    }
  }
}

void CModelDataSourceStorage::Destroy() {
  mInstances.clear();
  mSimulated.clear();
  mForFirstVisible.clear();
  mForContext.clear();
  mMaterialData.clear();
  mMeshMaterialData.clear();
}

void CModelDataSourceStorage::ResetToInitialState() {
  for (const rstl::single_ptr< CModelDataSourceInstance >& instance : mInstances) {
    instance->ResetToInitialState();
  }
}

void CModelDataSourceStorage::RegisterInstancingData(NRenderInstanced::CInstancingRegistration& registration) {
  for (const rstl::single_ptr< CModelDataSourceInstance >& instance : mInstances) {
    instance->RegisterInstancingData(registration);
  }
}

void CModelDataSourceStorage::Simulate(IModelDataSourceOwner& owner, float dt) {
  for (CModelDataSourceInstance* instance : mSimulated) {
    instance->Simulate(owner, dt);
  }
}

void CModelDataSourceStorage::PreRenderForFirstVisible(const CScene& scene, IModelDataSourceOwner& owner) {
  for (CModelDataSourceInstance* instance : mForFirstVisible) {
    instance->PreRenderForFirstVisible(scene, owner);
  }
}

void CModelDataSourceStorage::PreRenderForContext(const CScene& scene, const CSceneRenderContext& context,
                                                  IModelDataSourceOwner& owner) {
  for (CModelDataSourceInstance* instance : mForContext) {
    instance->PreRenderForContext(scene, context, owner);
  }
}

CModelDataSourceInstance::TPasses CModelDataSourceStorage::GetUsedPasses() const {
  uint passes = 0;
  for (const rstl::single_ptr< CModelDataSourceInstance >& instance : mInstances) {
    passes |= instance->GetUsedPasses().GetBits();
  }
  return CModelDataSourceInstance::TPasses(uchar(passes));
}

CModelDataSourceInstance::TTraits CModelDataSourceStorage::GetUsedTraits() const {
  uint traits = 0;
  for (const rstl::single_ptr< CModelDataSourceInstance >& instance : mInstances) {
    traits |= instance->GetUsedTraits().GetBits();
  }
  return CModelDataSourceInstance::TTraits(uchar(traits));
}

bool CModelDataSourceStorage::HasAnyOf(std::initializer_list< CFourCC > types) const {
  for (const rstl::single_ptr< CModelDataSourceInstance >& instance : mInstances) {
    for (const CFourCC& type : types) {
      if (type == instance->GetType()) {
        return true;
      }
    }
  }
  return false;
}

bool CModelDataSourceStorage::HasAnyExcluding(std::initializer_list< CFourCC > types) const {
  for (const rstl::single_ptr< CModelDataSourceInstance >& instance : mInstances) {
    bool found = false;
    for (const CFourCC& type : types) {
      if (type == instance->GetType()) {
        found = true;
        break;
      }
    }
    if (!found) {
      return true;
    }
  }
  return false;
}

void CModelDataSourceStorage::ProcessCommand(const IModelDataSourceInstanceCommand& command) {
  if (CModelDataSourceInstance* instance = ModelDataSourceInstanceForType(command.GetDestination())) {
    instance->ProcessCommand(command);
  }
}

CModelDataSourceInstance* CModelDataSourceStorage::ModelDataSourceInstanceForType(CFourCC type) {
  for (const rstl::single_ptr< CModelDataSourceInstance >& instance : mInstances) {
    if (instance->GetType() == type) {
      return instance.get();
    }
  }
  return nullptr;
}

const CModelDataSourceInstance* CModelDataSourceStorage::GetModelDataSourceInstanceForType(CFourCC type) const {
  for (const rstl::single_ptr< CModelDataSourceInstance >& instance : mInstances) {
    if (instance->GetType() == type) {
      return instance.get();
    }
  }
  return nullptr;
}
