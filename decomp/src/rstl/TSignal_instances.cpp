// The game has these for every kind of signal: Connect, and the four virtual functions of its slots.
#include "rstl/TSignal.hpp"

#include "Collision/CCollisionInfoList.hpp"
#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "rstl/growable_reserved_vector.hpp"

// Only their names matter here. The ones inside other classes get replaced by the real headers once those are written.
class CActorCollisionGOC;
class CAnimScriptNotify;
class CAnimUserNotify;
class CAudioSoundEffectEvent;
class CAxalHandle;
class CCharacterPrimitivesCollisionGOC;
class CContactResult;
class CDamageInfo;
class CDamageResult;
class CDataEnumValue;
class CDynamicActorCollisionGOC;
class CEntityGOC;
class CFSMProperties;
class CGameArchitectureOptions;
class CGameArea;
class CGameInstanceState;
class CGameObjectComponent;
class CLiquidVolumeDataWrapper;
class CMIDIEvent;
class CPFArea;
class CPFRegion;
class CTouchableTriggerGOC;
class ITouchableGOC;
enum class EFSMStateMsg : int;
namespace NAxal {
enum EEventType : int;
struct SRetronomeBeatSettings;
} // namespace NAxal
namespace NCameraData {
enum class ENotifyCameraState : int;
}
namespace NCollisionAvoidance {
struct SCollisionAvoidanceAgent;
enum class EOptimizationVelocityType : int;
} // namespace NCollisionAvoidance
namespace NDamageUtil {
struct SDamageParameters;
}
namespace NGameFlow {
enum class EGameFlowEvents : int;
enum class EGameFlowMessages : int;
} // namespace NGameFlow
namespace NTouchableTriggerUtils {
enum class EInhabitantType : int;
enum class EInhabitantContext : int;
} // namespace NTouchableTriggerUtils
namespace NUIRelayGOC {
struct SUIProxyEventData;
}
namespace NVertAnimUtil {
class CVertAnimUserNotify;
}
class CAudioMIDI {
public:
  class CMetaMessage;
};
class CRumbleManager {
public:
  enum ERumbleEventType : int;
};
class CScriptPlayerActorMP1 {
public:
  enum EEventActivationType : int;
};

#define SIGNAL(...)                                                                                                    \
  template rstl::single_ptr< ISlot > TSignalR< __VA_ARGS__ >::Connect(const TFunctorR< __VA_ARGS__ >&);

SIGNAL(const CContactResult, CStateManager&, const CContactResult&, const CContactResult&)
SIGNAL(const NTouchableTriggerUtils::EInhabitantType, const CStateManager&, const ITouchableGOC&, const CDataEnumValue&,
       const NTouchableTriggerUtils::EInhabitantContext)
SIGNAL(const bool, const CStateManager&, const ITouchableGOC&)
SIGNAL(const bool, CStateManager&)
SIGNAL(void)
SIGNAL(void, const CAudioMIDI::CMetaMessage&)
SIGNAL(void, const CAudioSoundEffectEvent&, CAudioManager::ESoundEventEvent)
SIGNAL(void, CAxalHandle&)
SIGNAL(void, const CDataEnumValue&, const CDataEnumValue&)
SIGNAL(void, const CDataEnumValue&, const bool)
SIGNAL(void, const CDataEnumValue&, const float)
SIGNAL(void, const CDataEnumValue&, const float, const float)
SIGNAL(void, const CDataEnumValue&, const int)
SIGNAL(void, CGameArchitectureOptions&)
SIGNAL(void, CGameArea&)
SIGNAL(void, CGameObjectComponent&)
SIGNAL(void, const CMIDIEvent&)
SIGNAL(void, const CPFArea&, const CPFRegion&)
SIGNAL(void, const CPFArea&, const int)
SIGNAL(void, CStateManager&)
SIGNAL(void, CStateManager&, CActorCollisionGOC&)
SIGNAL(void, CStateManager&, CActorCollisionGOC&, const CCollisionInfoList&)
SIGNAL(void, CStateManager&, const CAnimScriptNotify&)
SIGNAL(void, CStateManager&, const CAnimUserNotify&)
SIGNAL(void, CStateManager&, CCharacterPrimitivesCollisionGOC&, const CCollisionInfoList&)
SIGNAL(void, CStateManager&, const CDataEnumValue&, const NScriptMsg::SOriginator&)
SIGNAL(void, CStateManager&, CDynamicActorCollisionGOC&)
SIGNAL(void, CStateManager&, CDynamicActorCollisionGOC&, const CCollisionInfoList&)
SIGNAL(void, CStateManager&, CDynamicActorCollisionGOC&, const float)
SIGNAL(void, CStateManager&, CEntityGOC&)
SIGNAL(void, CStateManager&, CGameInstanceState&)
SIGNAL(void, CStateManager&, const CGuid&, const NScriptMsg::SOriginator&)
SIGNAL(void, CStateManager&, const CGuid&, const int, const int, const NScriptMsg::SOriginator&)
SIGNAL(void, CStateManager&, const CInt32POINodeMP1&, EUserEventType, const float)
SIGNAL(void, CStateManager&, const CLiquidVolumeDataWrapper&, const bool)
SIGNAL(void, CStateManager&, const CMIDIEvent&)
SIGNAL(void, CStateManager&, const CPFArea&)
SIGNAL(void, CStateManager&, const CPlayerMP1::EPlayerMorphBallStateMP1)
SIGNAL(void, CStateManager&, const CPlayerStateMP1::EPlayerVisorMP1)
SIGNAL(void, CStateManager&, const CPlayerStateMP1::EPlayerVisorMP1, const CPlayerStateMP1::EPlayerVisorMP1)
SIGNAL(void, CStateManager&, const CRumbleManager::ERumbleEventType, const CDataEnumValue&, const float)
SIGNAL(void, CStateManager&, CScriptPlayerActorMP1::EEventActivationType)
SIGNAL(void, CStateManager&, CTimeScaleRequest::ERequestCompletionReason)
SIGNAL(void, CStateManager&, const TUniqueId)
SIGNAL(void, CStateManager&, const TUniqueId&)
SIGNAL(void, CStateManager&, const TUniqueId&, CTouchableTriggerGOC&)
SIGNAL(void, CStateManager&, const TUniqueId&, CTouchableTriggerGOC&, const float)
SIGNAL(void, CStateManager&, const TUniqueId, const CTransform4f&, const TUniqueId)
SIGNAL(void, CStateManager&, const TUniqueId, const TUniqueId)
SIGNAL(void, CStateManager&, const CVector3f)
SIGNAL(void, CStateManager&, const CVector3f&)
SIGNAL(void, CStateManager&, const CVector3f&, const CVector2f&, const float)
SIGNAL(void, CStateManager&, const EFSMStateMsg, const CFSMProperties&, const float)
SIGNAL(void, CStateManager&, ITouchableGOC&, ITouchableGOC&)
SIGNAL(void, CStateManager&, NCameraData::ENotifyCameraState, const TUniqueId)
SIGNAL(void, CStateManager&, const NGameFlow::EGameFlowEvents)
SIGNAL(void, CStateManager&, const NGameFlow::EGameFlowMessages)
SIGNAL(void, CStateManager&, const NUIRelayGOC::SUIProxyEventData&)
SIGNAL(void, CStateManager&, const NVertAnimUtil::CVertAnimUserNotify&, const TUniqueId)
SIGNAL(void, CStateManager&, const bool)
SIGNAL(void, CStateManager&, const float)
SIGNAL(void, CStateManager&, const int)
SIGNAL(void, CStateManager&, const rstl::growable_reserved_vector< TUniqueId, 32 >&)
SIGNAL(void, CStateManager&, const uchar, ITouchableGOC&, ITouchableGOC&)
SIGNAL(void, CStateManager&, const uchar, const NDamageUtil::SDamageParameters&, const CDamageInfo&, CDamageResult&)
SIGNAL(void, const TUniqueId&)
SIGNAL(void, NAxal::EEventType, uint, const NAxal::SRetronomeBeatSettings&)
SIGNAL(void, const bool)
SIGNAL(void, float)
SIGNAL(void, const float, CStateManager&)
