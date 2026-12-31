#pragma once

#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Graphics/CModelDataSource.hpp"
#include "rstl/initializer_list.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CRenderModel;

// The data source instances of one drawn model, and what they add to its materials.
class CModelDataSourceStorage {
public:
  CModelDataSourceStorage();
  ~CModelDataSourceStorage();
  CModelDataSourceStorage(CModelDataSourceStorage&& other);
  CModelDataSourceStorage& operator=(CModelDataSourceStorage&& other);

  // Material data with these ids is left out from now on, also after a Rebuild.
  void AddDataExclusion(TMaterialDataMask excluded);
  void RemoveDataExclusion(TMaterialDataMask excluded);

  // Makes instances of all of the model's data sources. materials has an entry for each of its materials.
  void Rebuild(CModelDataSourceManager& manager, const CRenderModel& model,
               CModelDataSourceInstance::TMaterials& materials);
  void Destroy();

  void ResetToInitialState();
  void RegisterInstancingData(NRenderInstanced::CInstancingRegistration& registration);
  void Simulate(IModelDataSourceOwner& owner, float dt);
  void PreRenderForFirstVisible(const CScene& scene, IModelDataSourceOwner& owner);
  void PreRenderForContext(const CScene& scene, const CSceneRenderContext& context, IModelDataSourceOwner& owner);
  void ProcessCommand(const IModelDataSourceInstanceCommand& command); // passes it to the instance it is for

  CModelDataSourceInstance::TPasses GetUsedPasses() const; // of all of them together
  CModelDataSourceInstance::TTraits GetUsedTraits() const;
  bool HasAnyOf(std::initializer_list< CFourCC > types) const;
  bool HasAnyExcluding(std::initializer_list< CFourCC > types) const;
  CModelDataSourceInstance* ModelDataSourceInstanceForType(CFourCC type);
  const CModelDataSourceInstance* GetModelDataSourceInstanceForType(CFourCC type) const;

  // The name is a guess.
  inline const rstl::vector< CMeshMaterialInstanceData >& GetMeshMaterialData() const { return mMeshMaterialData; }

private:
  rstl::vector< rstl::single_ptr< CModelDataSourceInstance > > mInstances;
  // those that want each kind of call
  rstl::vector< CModelDataSourceInstance* > mSimulated;
  rstl::vector< CModelDataSourceInstance* > mForFirstVisible;
  rstl::vector< CModelDataSourceInstance* > mForContext;
  rstl::vector< const CMaterialData* > mMaterialData; // of all materials, one after the other
  rstl::vector< CMeshMaterialInstanceData > mMeshMaterialData;
  TMaterialDataMask mExcluded;
};
CHECK_SIZEOF(CModelDataSourceStorage, 0x70);
