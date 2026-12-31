#include "MetroidPrime/Typedefs/OrbitPositionControl/COrbitPositionControl_Joint.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/NGOCUtils.hpp"

COrbitPositionControl_Joint::COrbitPositionControl_Joint(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IOrbitPositionControl(properties), mNodeId(-2), mOverrideNodeId(-1) {}

COrbitPositionControl_Joint::~COrbitPositionControl_Joint() {}

TYPEDEF_CLASS_SOURCE(OrbitPositionControl_Joint, 0xab054402)
TYPEDEF_CLASS_BUILDS(OrbitPositionControl_Joint, OrbitPositionControl)

CVector3f COrbitPositionControl_Joint::GetAdjustedOrbitPosition(const CStateManager& mgr, const CEntityGOC& entity,
                                                                int index) {
  if (index < 0) {
    index = mOverrideNodeId;
    if (index == -1) {
      index = mNodeId;
    }
  }
  if (index != -1) {
    if (const CChar* character = NGOCUtils::GetCharacterForComponentId(entity.GetUniqueId(), mgr)) {
      if (index == -2) {
        index = mNodeId = character->GetNodeId(GetData().mJointName, NAnim::kAS_Any);
      }
      if (index != -1) {
        return character->GetOffset(index);
      }
    }
  }
  return entity.Placement().mTranslation;
}

int COrbitPositionControl_Joint::GetIndexHintFromPosition(const CStateManager& mgr, const CEntityGOC& entity,
                                                          const CVector3f& position) {
  return -1;
}

void COrbitPositionControl_Joint::OverrideOrbitPosition(const CAnimUserNotify& notify) {
  mOverrideNodeId = notify.GetNode();
}

void COrbitPositionControl_Joint::RevertOrbitPosition() { mOverrideNodeId = -1; }
