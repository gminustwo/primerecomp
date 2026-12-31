#include "MetroidPrime/Components/CLiquidInhabitantGOC.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/CDataEnumBitField.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CLiquidVolumeGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/ITouchableGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLiquidInhabitant.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLiquidTypeEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLiquidVolume.hpp"
#include "rstl/algorithm.hpp"

#include <float.h>

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_EnteredSurface = {0x2035c611};
static const NScriptMsg::EScriptEvent skSE_VolumeEntered = {0x9bddd43b};
static const NScriptMsg::EScriptEvent skSE_Entered = {0xb3a63387};
static const NScriptMsg::EScriptEvent skSE_ExitedSurface = {0xdef64b58};
static const NScriptMsg::EScriptEvent skSE_VolumeExited = {0xe704595e};
static const NScriptMsg::EScriptEvent skSE_Exited = {0xc9d1aa4};
static const ETypedefInterfaceType skLiquidTypeCriteria = ETypedefInterfaceType(0x19bd33ba);

COMPONENT_CASTS_SOURCE(CLiquidInhabitantGOC, 0x3449a5df)

COMPONENT_TYPE_SOURCE(CLiquidInhabitantGOC, 0x3449a5df)

COMPONENT_INTERFACE_SOURCE(CLiquidInhabitantGOC, 0x3449a5df)

void CLiquidInhabitantGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

void CLiquidInhabitantGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CLiquidInhabitantGOC::CLiquidInhabitantGOC(SGOComponentInfo& info)
: CGameObjectComponent(info), mActivatedFrame(0) {}

CLiquidInhabitantGOC::~CLiquidInhabitantGOC() {}

void CLiquidInhabitantGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  const EComponentInterfaceType kTouchable = EComponentInterfaceType(0x3f069be4);
  rstl::vector< TUniqueId > touchables;
  EntityGOC()->GetAllComponentsByInterfaceType(mgr.GetObjectManager(), kTouchable, touchables);
  if (touchables.size() == 1) {
    CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(touchables[0]);
    if (component != nullptr && component->GetInterfaceType() == kTouchable) {
      static_cast< ITouchableGOC* >(component)->SelfTouchTags().TrySetBitValue(
          Properties< SLdrLiquidInhabitant >().x8_, true);
    }
  }
}

rstl::single_ptr< ISlot > CLiquidInhabitantGOC::AddInLiquidStateChangeCallback(
    TFunctorR< void, CStateManager&, const CLiquidVolumeDataWrapper&, const bool > callback) {
  return mInLiquidStateChange.Connect(callback);
}

rstl::single_ptr< ISlot >
CLiquidInhabitantGOC::AddAllowSurfaceEffectsCallback(TFunctorR< const bool, CStateManager& > callback) {
  return mAllowSurfaceEffects.Connect(callback);
}

void CLiquidInhabitantGOC::EnterLiquidVolume(CStateManager& mgr, const CLiquidVolumeGOC& volume,
                                             const SLdrLiquidVolumeData& data) {
  const int count = mVolumes.size();
  CVector3f point;
  CVector3f normal;
  const bool close = IsCloseToSurface(mgr, volume, point, normal);
  if (CChar* const character = NEntityUtils::CharacterFromEntity(mgr, *EntityGOC())) {
    character->SetCurrentMaterial(data.mMaterialTypeEnum);
  }
  if (mVolumes.size() < 10) {
    mVolumes.emplace_front(volume.GetUniqueId(), data);
    mInLiquidStateChange.Send(mgr, mVolumes.front(), close);
  }
  if (count == 0 && IsReallyActive()) {
    if (close && mActivatedFrame < mgr.GetFrameCount()) {
      GenerateSurfaceEvents(mgr, skSE_EnteredSurface, rstl::string_l("EnteredLiquid"), point, normal, data.x0_);
    }
    GenerateEvents(mgr, skSE_VolumeEntered, OriginatorOf(volume), data.x0_);
    GenerateEvents(mgr, skSE_Entered, OriginatorOf(*this), data.x0_);
  }
}

void CLiquidInhabitantGOC::ExitLiquidVolume(CStateManager& mgr, const CLiquidVolumeGOC& volume) {
  CVector3f point;
  CVector3f normal;
  const bool close = IsCloseToSurface(mgr, volume, point, normal);
  const TVolumes::iterator it =
      rstl::find(mVolumes.begin(), mVolumes.end(), CLiquidVolumeDataWrapper(volume.GetUniqueId()));
  if (it == mVolumes.end()) {
    return;
  }
  const TUniqueId newest = mVolumes.front().GetId();
  mVolumes.erase(it);
  if (mVolumes.empty()) {
    mInLiquidStateChange.Send(mgr, CLiquidVolumeDataWrapper(), close);
    if (IsReallyActive()) {
      const CDataEnumValue& type = volume.GetData().x0_;
      if (close) {
        GenerateSurfaceEvents(mgr, skSE_ExitedSurface, rstl::string_l("ExitedLiquid"), point, normal, type);
      }
      GenerateEvents(mgr, skSE_VolumeExited, OriginatorOf(volume), volume.GetData().x0_);
      GenerateEvents(mgr, skSE_Exited, OriginatorOf(*this), volume.GetData().x0_);
    }
  } else if (newest != mVolumes.front().GetId()) {
    mInLiquidStateChange.Send(mgr, mVolumes.front(), close);
  }
}

bool CLiquidInhabitantGOC::IsCloseToSurface(CStateManager& mgr, const CLiquidVolumeGOC& volume, CVector3f& point,
                                            CVector3f& normal) const {
  const CVector3f position = EntityGOC()->Placement().mTransform.GetTranslation();
  if (!volume.GetClosestSurfacePoint(mgr, position, point, normal)) {
    return false;
  }
  const rstl::optional_object< CAABox > bounds = NEntityUtils::GetTouchBounds(*EntityGOC(), mgr);
  if (!bounds.valid()) {
    return false;
  }
  const float reach = (bounds->GetMaxPoint().GetY() - bounds->GetMinPoint().GetY()) * 0.5f + 1.f;
  return (point - position).MagSquared() <= reach * reach;
}

void CLiquidInhabitantGOC::GenerateSurfaceEvents(CStateManager& mgr, NScriptMsg::EScriptEvent event,
                                                 const rstl::string& effect, const CVector3f& point,
                                                 const CVector3f& normal, const CDataEnumValue& liquidType) {
  static const CVector3f skForward(0.f, 0.f, 1.f);
  const CTransform4f xf = CTransform4f::FromColumns(CVector3f::Cross(normal, skForward), normal, skForward, point);
  const SConnectionRange connections = GetConnectionRange(event, skLiquidTypeCriteria);
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    const SLdrLiquidTypeEventCriteria* const criterion =
        static_cast< const SLdrLiquidTypeEventCriteria* >(it->mCriteria.get());
    if (criterion->x70_ || criterion->x8_.IsBitSet(liquidType)) {
      QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(),
                                       NScriptMsg::SOriginator(GetUniqueId(), xf));
    }
  }
  if (!mAllowSurfaceEffects.SendUntilFalse(mgr)) {
    return;
  }
  if (CChar* const character = NEntityUtils::CharacterFromEntity(mgr, *EntityGOC())) {
    const rstl::optional_object< int > id = character->GetEffectId(effect);
    if (id.valid()) {
      character->PlayOneShotEffect(*id, false, nullptr, nullptr);
    }
  }
}

void CLiquidInhabitantGOC::GenerateEvents(CStateManager& mgr, NScriptMsg::EScriptEvent event,
                                          const NScriptMsg::SOriginator& originator, const CDataEnumValue& liquidType) {
  const SConnectionRange connections = GetConnectionRange(event, skLiquidTypeCriteria);
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    const SLdrLiquidTypeEventCriteria* const criterion =
        static_cast< const SLdrLiquidTypeEventCriteria* >(it->mCriteria.get());
    if (criterion->x70_ || criterion->x8_.IsBitSet(liquidType)) {
      QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), originator);
    }
  }
}

bool CLiquidInhabitantGOC::IsInDamagingLiquid(const CStateManager& mgr) const {
  if (mVolumes.empty()) {
    return false;
  }
  for (const CLiquidVolumeDataWrapper& entry : mVolumes) {
    const CLiquidVolumeGOC* const volume =
        CLiquidVolumeGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(entry.GetId()));
    if (volume != nullptr &&
        volume->EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(0x3175df36)) != kInvalidUniqueId) {
      return true;
    }
  }
  return false;
}

// The highest one of the liquids it is in.
bool CLiquidInhabitantGOC::GetSurfacePoint(const CStateManager& mgr, CVector3f& point) const {
  if (mVolumes.empty()) {
    return false;
  }
  const CVector3f position = EntityGOC()->Placement().mTransform.GetTranslation();
  float highest = -FLT_MAX;
  for (const CLiquidVolumeDataWrapper& entry : mVolumes) {
    CVector3f surface;
    CVector3f normal;
    const CLiquidVolumeGOC* const volume =
        CLiquidVolumeGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(entry.GetId()));
    if (volume != nullptr && volume->GetClosestSurfacePoint(mgr, position, surface, normal) &&
        surface.GetY() > highest) {
      point = surface;
      highest = surface.GetY();
    }
  }
  return highest > -FLT_MAX;
}

float CLiquidInhabitantGOC::GetDepth(const CStateManager& mgr) const {
  CVector3f surface;
  if (!mVolumes.empty()) {
    const CVector3f position = EntityGOC()->Placement().mTransform.GetTranslation();
    if (GetSurfacePoint(mgr, surface)) {
      return surface.GetY() - position.GetY();
    }
  }
  return 0.f;
}

const CDataEnumValue& CLiquidInhabitantGOC::GetLiquidType(const CStateManager& mgr) const {
  if (!mVolumes.empty()) {
    if (const CLiquidVolumeGOC* const volume =
            CLiquidVolumeGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mVolumes.back().GetId()))) {
      return volume->GetData().x0_;
    }
  }
  return CDataEnumValue::Invalid();
}

void CLiquidInhabitantGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mActivatedFrame = mgr.GetFrameCount();
  }
}

COMPONENT_CONSTRUCT(CLiquidInhabitantGOC)
COMPONENT_SIZE(CLiquidInhabitantGOC)
