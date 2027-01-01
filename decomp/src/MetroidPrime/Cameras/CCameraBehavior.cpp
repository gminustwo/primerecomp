#include "MetroidPrime/Cameras/CCameraBehavior.hpp"

CCameraBehavior::CCameraBehavior(NCameraData::ECameraBehaviorType type) : mType(type) {}

CCameraBehavior::~CCameraBehavior() {}

void CCameraBehavior::Initialize(CStateManager& mgr, const CGameCamera& camera) {}

void CCameraBehavior::ProcessInput(CStateManager& mgr, const CFinalInput& input,
                                   const CGameCamera& camera) {}

void CCameraBehavior::AfterUpdate(CStateManager& mgr, float dt, const CGameCamera& camera) {}

void CCameraBehavior::Cleanup(CStateManager& mgr, const CGameCamera& camera) {}
