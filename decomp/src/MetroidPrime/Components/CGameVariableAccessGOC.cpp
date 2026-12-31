#include "MetroidPrime/Components/CGameVariableAccessGOC.hpp"

#include "Kyoto/Graphics/CLight.hpp"
#include "Kyoto/Math/CColor4f16.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Components/CEffectVariableDriverGOC.hpp"
#include "MetroidPrime/Components/CLightDynamicGOC.hpp"
#include "MetroidPrime/Components/CLightStaticGOC.hpp"
#include "MetroidPrime/Components/IMaterialVariableDriverGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameVariableAccess.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_Object = {0x7f8b26ec};
static const NScriptMsg::EScriptLink skSL_Driver = {0x81d4b570};
static const EComponentInterfaceType skEffectVariableDriverInterface = EComponentInterfaceType(0xfd5075f3);
static const EComponentInterfaceType skMaterialVariableDriverInterface = EComponentInterfaceType(0xe1684060);
static const EComponentInterfaceType skLightStaticInterface = EComponentInterfaceType(0x2be8bc19);
static const EComponentInterfaceType skLightDynamicInterface = EComponentInterfaceType(0x9ee5541d);

enum EVariable {
  kV_Position,
  kV_Up,
  kV_PositionInCamera,
  kV_UpInCamera,
  kV_Scale,
  kV_DirectionToCamera,
  kV_DistanceToCamera,
  kV_LightIntensity,
  kV_LightColor,
  kV_LightScaledColor
};

static inline CEffectVariableDriverGOC* EffectDriverOf(const CGameObjectComponent& component, CStateManager& mgr) {
  return CEffectVariableDriverGOC::CastToPtr(mgr.ObjectManager().ComponentById(
      component.FindLinkedComponent(mgr.GetObjectManager(), skSL_Driver, skEffectVariableDriverInterface)));
}

static inline IMaterialVariableDriverGOC* MaterialDriverOf(const CGameObjectComponent& component, CStateManager& mgr) {
  CGameObjectComponent* const driver = mgr.ObjectManager().ComponentById(
      component.FindLinkedComponent(mgr.GetObjectManager(), skSL_Driver, skMaterialVariableDriverInterface));
  if (driver != nullptr && driver->GetInterfaceType() == skMaterialVariableDriverInterface) {
    return static_cast< IMaterialVariableDriverGOC* >(driver);
  }
  return nullptr;
}

static inline void Apply(CStateManager& mgr, const CGameObjectComponent& component, float value) {
  if (CEffectVariableDriverGOC* const effect = EffectDriverOf(component, mgr)) {
    effect->ApplyFloat(mgr, value);
  } else if (IMaterialVariableDriverGOC* const material = MaterialDriverOf(component, mgr)) {
    material->ApplyFloat(mgr, value);
  }
}

static inline void Apply(CStateManager& mgr, const CGameObjectComponent& component, const CVector3f& value) {
  if (CEffectVariableDriverGOC* const effect = EffectDriverOf(component, mgr)) {
    effect->ApplyVector3(mgr, value);
  } else if (IMaterialVariableDriverGOC* const material = MaterialDriverOf(component, mgr)) {
    material->ApplyVector3f(mgr, value);
  }
}

static inline void Apply(CStateManager& mgr, const CGameObjectComponent& component, const CColor4f& value) {
  if (CEffectVariableDriverGOC* const effect = EffectDriverOf(component, mgr)) {
    effect->ApplyColor(mgr, CColor4f16::FromColor4f(value));
  } else if (IMaterialVariableDriverGOC* const material = MaterialDriverOf(component, mgr)) {
    material->ApplyColor(mgr, value);
  }
}

static inline const CLight* LightOf(const CGameObjectComponent& component, CStateManager& mgr) {
  if (const CLightStaticGOC* const light = CLightStaticGOC::CastToPtr(mgr.ObjectManager().ComponentById(
          component.FindLinkedComponent(mgr.GetObjectManager(), skSL_Object, skLightStaticInterface)))) {
    return light->GetLight();
  }
  if (const CLightDynamicGOC* const light = CLightDynamicGOC::CastToPtr(mgr.ObjectManager().ComponentById(
          component.FindLinkedComponent(mgr.GetObjectManager(), skSL_Object, skLightDynamicInterface)))) {
    return light->GetLight();
  }
  return nullptr;
}

static inline const CEntityGOC::SPlacement& CameraPlacement(CStateManager& mgr) {
  return mgr.GetDisplayManager()->GetCameraManager()->GetCurrentCamera(mgr)->GetPlacement();
}

COMPONENT_CASTS_SOURCE(CGameVariableAccessGOC, 0xea33d242)

CGameVariableAccessGOC::CGameVariableAccessGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CGameVariableAccessGOC::Think) {}

CGameVariableAccessGOC::~CGameVariableAccessGOC() {}

COMPONENT_TYPE_SOURCE(CGameVariableAccessGOC, 0xea33d242)

COMPONENT_INTERFACE_SOURCE(CGameVariableAccessGOC, 0xea33d242)

void CGameVariableAccessGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

void CGameVariableAccessGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
}

void CGameVariableAccessGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CGameVariableAccessGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

void CGameVariableAccessGOC::Think(CStateManager& mgr, float dt) {
  const CGameObjectComponent* const object =
      mgr.GetObjectManager().GetComponentById(FindLinkedObject(mgr.GetObjectManager(), skSL_Object));
  if (object == nullptr) {
    return;
  }
  switch (int(Properties< SLdrGameVariableAccess >().mGameVariableAccessType)) {
  case kV_Position:
    Apply(mgr, *this, object->EntityGOC()->Placement().mTranslation);
    break;
  case kV_Up:
    Apply(mgr, *this, object->EntityGOC()->Placement().mTransform.GetColumn(2));
    break;
  case kV_PositionInCamera: {
    const CVector3f position = object->EntityGOC()->Placement().mTranslation;
    const CTransform4f& camera = CameraPlacement(mgr).mTransform;
    Apply(mgr, *this, camera.TransposeRotate(position - camera.GetTranslation()));
    break;
  }
  case kV_UpInCamera: {
    const CVector3f up = object->EntityGOC()->Placement().mTransform.GetColumn(2);
    Apply(mgr, *this, CameraPlacement(mgr).mTransform.TransposeRotate(up));
    break;
  }
  case kV_Scale:
    Apply(mgr, *this, object->EntityGOC()->Placement().mScale);
    break;
  case kV_DirectionToCamera: {
    const CVector3f& camera = CameraPlacement(mgr).mTranslation;
    Apply(
        mgr, *this,
        (camera - object->EntityGOC()->Placement().mTranslation).AsNormalizedOrZero());
    break;
  }
  case kV_DistanceToCamera: {
    const CVector3f& camera = CameraPlacement(mgr).mTranslation;
    Apply(mgr, *this,
          (camera - object->EntityGOC()->Placement().mTranslation).Magnitude());
    break;
  }
  case kV_LightIntensity:
    if (const CLight* const light = LightOf(*this, mgr)) {
      Apply(mgr, *this, light->GetIntensity().mValue);
    }
    break;
  case kV_LightColor:
    if (const CLight* const light = LightOf(*this, mgr)) {
      Apply(mgr, *this, light->GetColors().mColor);
    }
    break;
  case kV_LightScaledColor:
    if (const CLight* const light = LightOf(*this, mgr)) {
      Apply(mgr, *this, light->GetScaledColor());
    }
    break;
  }
}

COMPONENT_CONSTRUCT(CGameVariableAccessGOC)
COMPONENT_SIZE(CGameVariableAccessGOC)
