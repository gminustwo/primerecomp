#include "MetroidPrime/NRenderer_MPT.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Graphics/CDecalMemoryManager.hpp"
#include "Kyoto/Graphics/CModelCustomDataMPT.hpp"
#include "Kyoto/Graphics/CModelDataSourceManager.hpp"
#include "Kyoto/Graphics/NGraphicsServerCmdProc.hpp"
#include "Kyoto/Graphics/NModelCustomData.hpp"
#include "Kyoto/Graphics/NModelDataSource.hpp"
#include "Kyoto/Materials/CFeatureDefinitionCache.hpp"
#include "Kyoto/Materials/MaterialTechnique.hpp"
#include "Kyoto/Materials/NGraphicsMaterial.hpp"
#include "Kyoto/Materials/NMaterialArchive.hpp"
#include "Kyoto/Threads/CMutex.hpp"
#include "MetroidPrime/Materials/NMetroidMaterial.hpp"
#include "MetroidPrime/NRenderDecalMPT.hpp"

// The game keeps no names of what this file has for itself.
static bool OnDeviceStatusChanged(NGraphicsServerCmdProc::EDeviceStatus status) {
  switch (status) {
  case NGraphicsServerCmdProc::kDS_Unknown0:
    NRenderDecal::pre_allocate_decal_memory();
    NRenderDecalMPT::pre_cache_weapon_decal_memory();
    break;
  case NGraphicsServerCmdProc::kDS_Shutdown:
    NRenderDecal::release_decal_memory();
    break;
  default:
    break;
  }
  return true;
}

static int sReferences;
static NMaterialUtil::TEnumerateFeatureDefinitionEntriesFunc spEngineFeatures; // what was set before
static NGraphicsServerCmdProc::SStatusChangedCallback sStatusChangedCallback(&OnDeviceStatusChanged);
static CMutex sMutex(CMutex::kR_Yes);

static void EnumerateFeatureDefinitionEntries(rstl::vector< NMaterialUtil::SFeatureDefinitionEntry >& entries) {
  if (spEngineFeatures != nullptr) {
    spEngineFeatures(entries);
  }
  NMetroidMaterial::AddRendererMPTFeatureDefinitions(entries);
}

static CModelDataSourceManager* BuildModelDataSourceManager(void*) { return NEW CModelDataSourceManager(); }

namespace NRenderer_MPT {

CSystemRef::CSystemRef() {
  sMutex.Lock();
  if (sReferences++ == 0) {
    NGraphicsServerCmdProc::add_status_changed_callback(&sStatusChangedCallback);
    NMetroidMaterial::AddRendererMPTMaterialTechniqueOverrides();

    NGraphicsMaterial::TDescriptions descriptions;
    NMetroidMaterial::AddRendererMPTMaterialFunctionDescs(descriptions);
    NMaterialArchive::AddEngineMaterialFunctionDescs(descriptions);
    NGraphicsMaterial::SetMaterialDescriptions(descriptions);

    spEngineFeatures = NMaterialUtil::get_enumerate_feature_definition_entries_callback();
    NMaterialUtil::set_enumerate_feature_definition_entries_callback(&EnumerateFeatureDefinitionEntries);

    NModelDataSource::TLoaderArrays loaders;
    NModelDataSource::add_metroid_model_data_source_loaders(loaders);
    NModelDataSource::add_engine_native_model_data_source_loaders(loaders);
    NModelDataSource::set_loader_arrays(loaders);
    NModelDataSource::set_data_source_manager_builder(&BuildModelDataSourceManager, nullptr);
    NModelCustomData::set_loader(CModelCustomDataMPT::GetLoader());
  }
  sMutex.Unlock();
}

CSystemRef::~CSystemRef() {
  sMutex.Lock();
  if (--sReferences == 0) {
    NMaterialUtil::set_enumerate_feature_definition_entries_callback(spEngineFeatures);
    NGraphicsMaterial::SetMaterialDescriptions(NGraphicsMaterial::TDescriptions());
    NMaterialTechnique::clear_technique_overrides();
    NGraphicsServerCmdProc::remove_status_changed_callback(&sStatusChangedCallback);
  }
  sMutex.Unlock();
}

} // namespace NRenderer_MPT
