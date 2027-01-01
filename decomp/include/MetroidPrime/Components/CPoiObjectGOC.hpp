#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NComponentSpatialLookup.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPoiObject.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/TPrimitiveShapeList.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/IPrimitiveShapeData.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CPoiObjectGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CPoiObjectGOC);

  CPoiObjectGOC(SGOComponentInfo& info);
  ~CPoiObjectGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void UpdateThinkState();

  void AddToSpatialLookup(CStateManager& mgr);

  void RemoveFromSpatialLookup();

  inline const SLdrPoiObject& GetPoiProperties() const { return Properties< SLdrPoiObject >(); }
  inline const CVector3f& GetVelocity() const { return mVelocity; }

private:
  TFrameSignal::slot mThinkSlot;
  TPrimitiveShapeList mShapes;
  rstl::optional_object< NComponentSpatialLookup::CComponentHandle > mLookupHandle;
  CVector3f mVelocity;
  CVector3f mLastPosition;
};
CHECK_SIZEOF(CPoiObjectGOC, 0x100);
