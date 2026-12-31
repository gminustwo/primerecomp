#include "MetroidPrime/IAreaGameLogic.hpp"

#include "Kyoto/CToken.hpp"

IAreaGameLogic::~IAreaGameLogic() {}
void IAreaGameLogic::AliveUpdate(float) {}
void IAreaGameLogic::AreaPreloaded(CStateManager&) {}
void IAreaGameLogic::AreaLoaded(CStateManager&) {}
bool IAreaGameLogic::AreaUnloading(CStateManager&) { return true; }
void IAreaGameLogic::UpdatePathFindAreaTransform() {}

IAreaGameLogic::IAreaGameLogic(CGameArea& area, CFourCC type) : mArea(area), mType(type), mObjectsLoaded(false) {}

void IAreaGameLogic::BeginLoadingContent() {}
bool IAreaGameLogic::UpdateLoadingContent() { return false; }
void IAreaGameLogic::BeginUnloadingContent() {}
bool IAreaGameLogic::UpdateUnloadingContent() { return false; }
void IAreaGameLogic::CacheTokenList(rstl::vector< CToken >&) {}
TGameObjectSmallLists IAreaGameLogic::BuildAdditionalObjectSmallLists() const { return TGameObjectSmallLists(); }
