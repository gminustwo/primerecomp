#include "Kyoto/Graphics/CModelDataSource.hpp"

IModelDataSourceOwner::~IModelDataSourceOwner() {}

CModelDataSource::CModelDataSource(CFourCC type) : mType(type) {}

CModelDataSource::~CModelDataSource() {}

void CModelDataSource::PutTo(COutputStream& out) const { mType.PutTo(out); }

CModelDataSourceInstance::CModelDataSourceInstance(CFourCC type) : mType(type) {}

CModelDataSourceInstance::~CModelDataSourceInstance() {}

void CModelDataSourceInstance::Simulate(IModelDataSourceOwner&, float) {}

void CModelDataSourceInstance::PreRenderForFirstVisible(const CScene&, IModelDataSourceOwner&) {}

void CModelDataSourceInstance::PreRenderForContext(const CScene&, const CSceneRenderContext&, IModelDataSourceOwner&) {}

CModelDataSourceInstance::TTraits CModelDataSourceInstance::GetUsedTraits() const { return TTraits(); }

void CModelDataSourceInstance::RegisterInstancingData(NRenderInstanced::CInstancingRegistration&) {}

void CModelDataSourceInstance::ProcessCommand(const IModelDataSourceInstanceCommand&) {}
