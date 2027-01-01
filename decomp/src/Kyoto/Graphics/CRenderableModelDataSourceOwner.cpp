#include "Kyoto/Graphics/CRenderableModelDataSourceOwner.hpp"

#include "Kyoto/Graphics/CModelDataSourceStorage.hpp"
#include "Kyoto/Graphics/CRenderable.hpp"

void CRenderableModelDataSourceOwner::AddDataExclusion(TMaterialDataMask excluded) {
  mDataSources.AddDataExclusion(excluded);
}

void CRenderableModelDataSourceOwner::RemoveDataExclusion(TMaterialDataMask excluded) {
  mDataSources.RemoveDataExclusion(excluded);
}

CAABox CRenderableModelDataSourceOwner::GetBounds() const { return mRenderable.GetBounds(); }

void CRenderableModelDataSourceOwner::SetBoundPadding(const CVector3f& padding) { mBoundPadding = padding; }

CRenderableModelDataSourceOwner::~CRenderableModelDataSourceOwner() {}
