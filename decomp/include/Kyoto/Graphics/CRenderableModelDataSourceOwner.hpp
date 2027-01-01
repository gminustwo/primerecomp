#pragma once

#include "Kyoto/Graphics/CModelDataSource.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CModelDataSourceStorage;
class CRenderable;

// What the data sources of a drawn model get to see of it. The names of the fields are guesses.
class CRenderableModelDataSourceOwner : public IModelDataSourceOwner {
public:
  inline CRenderableModelDataSourceOwner(const CRenderable& renderable, CModelDataSourceStorage& dataSources)
  : mRenderable(renderable), mDataSources(dataSources) {}
  ~CRenderableModelDataSourceOwner() override;
  void AddDataExclusion(TMaterialDataMask excluded) override;
  void RemoveDataExclusion(TMaterialDataMask excluded) override;
  CAABox GetBounds() const override;
  void SetBoundPadding(const CVector3f& padding) override;

  // The name is a guess.
  inline const rstl::optional_object< CVector3f >& GetBoundPadding() const { return mBoundPadding; }

private:
  const CRenderable& mRenderable;
  CModelDataSourceStorage& mDataSources;
  rstl::optional_object< CVector3f > mBoundPadding;
};
CHECK_SIZEOF(CRenderableModelDataSourceOwner, 0x28);
