#include "MetroidPrime/Typedefs/AnimationGridDriver/CAnimGridDriverTrackObject.hpp"

CAnimGridDriverTrackObject::CAnimGridDriverTrackObject(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IAnimationGridDriver(properties), mLogic(GetData()) {}

CAnimGridDriverTrackObject::~CAnimGridDriverTrackObject() {}

TYPEDEF_CLASS_SOURCE(AnimGridDriverTrackObject, 0xfe714ac1)
TYPEDEF_CLASS_BUILDS(AnimGridDriverTrackObject, AnimationGridDriver)

CVector2f CAnimGridDriverTrackObject::Drive(CStateManager& mgr, float dt, const CEntityGOC* target) {
  return mLogic.UpdateGrid(mgr, dt, target);
}

void CAnimGridDriverTrackObject::Reset(CStateManager& mgr) { mLogic.Reset(mgr); }

void CAnimGridDriverTrackObject::Configure(CStateManager& mgr, TUniqueId id,
                                           const TFunctorR< void, CStateManager&, const ELogicEvent >& callback) {
  mLogic.Configure(mgr, id, callback);
}
