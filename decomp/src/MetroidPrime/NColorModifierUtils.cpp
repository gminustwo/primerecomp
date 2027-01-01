#include "MetroidPrime/NColorModifierUtils.hpp"

#include "Kyoto/Math/CColor4f16.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CEffectVariableDriverGOC.hpp"
#include "MetroidPrime/Components/CRenderDecalGOC.hpp"
#include "MetroidPrime/Components/CRoomSettingsGOC.hpp"
#include "MetroidPrime/Components/CSkyboxGOC.hpp"
#include "MetroidPrime/Components/CTextPaneGOC.hpp"
#include "MetroidPrime/Components/IMaterialVariableDriverGOC.hpp"

static const EComponentInterfaceType skRenderDecalInterface = EComponentInterfaceType(0xd7b10efd);
static const EComponentInterfaceType skEffectVariableDriverInterface = EComponentInterfaceType(0xfd5075f3);
static const EComponentInterfaceType skMaterialVariableDriverInterface = EComponentInterfaceType(0xe1684060);
static const EComponentInterfaceType skRoomSettingsInterface = EComponentInterfaceType(0x160e9af9);
static const EComponentInterfaceType skTextPaneInterface = EComponentInterfaceType(0x47f1169b);
static const EComponentInterfaceType skSkyboxInterface = EComponentInterfaceType(0x5112a065);

namespace NColorModifierUtils {

CSetColorEffectVisitorNc::CSetColorEffectVisitorNc(IRenderMethod::EColorEffect effect, const CColor4f& color)
: mEffect(effect), mColor(color) {}

void CSetColorEffectVisitorNc::Visit(CStateManager& mgr, IRenderMethod& method) {
  method.SetColorEffect(mEffect, mColor);
}

void ApplyNewColor(CStateManager& mgr, const CColor4f& color, NColorModifierUtils::EMode mode, const CGameObjectComponent& component,
                   const NScriptMsg::EScriptLink& link) {
  CStateManagerObject& objects = mgr.ObjectManager();
  switch (mode) {
  case kM_ColorEffect3: {
    NGOCIter::CLinkedObjectRange linked = component.LinkedObjectRange(objects, link, nullptr);
    ApplyColorEffect(mgr, linked, IRenderMethod::kCE_Effect3, color);

    NGOCIter::CLinkedComponentRange decals =
        component.LinkedComponentRange(objects, link, skRenderDecalInterface, nullptr);
    for (TUniqueId id : decals) {
      if (CRenderDecalGOC* const decal = static_cast< CRenderDecalGOC* >(objects.ComponentById(id))) {
        decal->SetDecalAlbedo(mgr, color);
      }
    }
    NGOCIter::CLinkedComponentRange effects =
        component.LinkedComponentRange(objects, link, skEffectVariableDriverInterface, nullptr);
    for (TUniqueId id : effects) {
      if (CEffectVariableDriverGOC* const driver = static_cast< CEffectVariableDriverGOC* >(objects.ComponentById(id))) {
        driver->ApplyColor(mgr, CColor4f16::FromColor4f(color));
      }
    }
    NGOCIter::CLinkedComponentRange materials =
        component.LinkedComponentRange(objects, link, skMaterialVariableDriverInterface, nullptr);
    for (TUniqueId id : materials) {
      if (IMaterialVariableDriverGOC* const driver =
              static_cast< IMaterialVariableDriverGOC* >(objects.ComponentById(id))) {
        driver->ApplyColor(mgr, color);
      }
    }
    break;
  }
  case kM_BakedLighting: {
    NGOCIter::CLinkedComponentRange rooms =
        component.LinkedComponentRange(objects, link, skRoomSettingsInterface, nullptr);
    for (TUniqueId id : rooms) {
      if (CRoomSettingsGOC* const room = CRoomSettingsGOC::CastToPtr(objects.ComponentById(id))) {
        room->SetBakedLightingModulationColor(color);
      }
    }
    break;
  }
  case kM_ColorEffect0: {
    NGOCIter::CLinkedObjectRange linked = component.LinkedObjectRange(objects, link, nullptr);
    ApplyColorEffect(mgr, linked, IRenderMethod::kCE_Effect0, color);
    break;
  }
  case kM_ColorEffect1: {
    NGOCIter::CLinkedObjectRange linked = component.LinkedObjectRange(objects, link, nullptr);
    ApplyColorEffect(mgr, linked, IRenderMethod::kCE_Effect1, color);
    break;
  }
  }
}

template < typename T >
static inline T* FirstComponent(CStateManagerObject& objects, const CEntityGOC& entity, EComponentInterfaceType type) {
  const TUniqueId id = entity.GetFirstComponentByInterfaceType(objects, type);
  return id != kInvalidUniqueId ? static_cast< T* >(objects.ComponentById(id)) : nullptr;
}

void ApplyColorEffect(CStateManager& mgr, NGOCIter::CLinkedObjectRange& linked, IRenderMethod::EColorEffect effect,
                      const CColor4f& color) {
  CStateManagerObject& objects = mgr.ObjectManager();
  for (TUniqueId id : linked) {
    CGameObjectComponent* const component = objects.ComponentById(id);
    if (component == nullptr) {
      continue;
    }
    CEntityGOC* const entity = component->EntityGOC();
    if (entity == nullptr) {
      continue;
    }
    if (entity->HasRenderMethod()) {
      CSetColorEffectVisitorNc visitor(effect, color);
      entity->VisitRenderMethodsNc(mgr, visitor);
    } else {
      if (CTextPaneGOC* const text = FirstComponent< CTextPaneGOC >(objects, *entity, skTextPaneInterface)) {
        text->SetColorEffect(effect, color);
      }
      if (CSkyboxGOC* const skybox = FirstComponent< CSkyboxGOC >(objects, *entity, skSkyboxInterface)) {
        skybox->SetColorEffect(effect, color);
      }
    }
  }
}

} // namespace NColorModifierUtils
