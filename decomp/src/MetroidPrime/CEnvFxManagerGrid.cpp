#include "MetroidPrime/CEnvFxManagerGrid.hpp"

#include "MetroidPrime/CEnvFxContextSceneNodeMPTProxy.hpp"

CEnvFxManagerGridVisibility::CEnvFxManagerGridVisibility() {}

void CEnvFxManagerGridVisibility::Initialize(int count) {
  mVisible.resize(count, false);
  mHeights.resize(count, -100000.f);
}

CEnvFxManagerGrid::CEnvFxManagerGrid(const CVector2_Fixed8_8& position, const CVector2_Fixed8_8& extent, int capacity)
: mPosition(position), mExtent(extent), mDensity(1.f) {
  mParticles.reserve(capacity);
  mVariants.reserve(capacity);
}

namespace NEnvFxManagerGridPrivate {
// Asks for memory only when the other has more room.
template < typename V >
void copy_pod_vector_fixed_mem(V& to, const V& from) {
  to.reserve(ulong(from.capacity()));
  to.resize_uninitialized(ulong(from.size()));
  auto item = to.begin();
  for (auto it = from.begin(); it != from.end(); ++it, ++item) {
    *item = *it;
  }
}
} // namespace NEnvFxManagerGridPrivate

void NEnvFxManager::copy_grid_cells(rstl::vector< CEnvFxManagerGrid >& to,
                                    const rstl::vector< CEnvFxManagerGrid >& from) {
  if (to.size() != from.size()) {
    to.resize(from.size(), CEnvFxManagerGrid());
  }
  for (int i = 0; i < from.size(); ++i) {
    const CEnvFxManagerGrid& source = from[i];
    CEnvFxManagerGrid& grid = to[i];
    grid.mPosition = source.mPosition;
    grid.mExtent = source.mExtent;
    NEnvFxManagerGridPrivate::copy_pod_vector_fixed_mem(grid.mParticles, source.mParticles);
    NEnvFxManagerGridPrivate::copy_pod_vector_fixed_mem(grid.mVariants, source.mVariants);
  }
}

SEnvFxRenderData& SEnvFxRenderData::operator=(const SEnvFxRenderData& other) {
  mType = other.mType;
  mOpacity = other.mOpacity;
  mColorIntensity = other.mColorIntensity;
  mVisibility = other.mVisibility;
  mModelToWorld = other.mModelToWorld;
  NEnvFxManager::copy_grid_cells(mGrids, other.mGrids);
  return *this;
}
