#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class IPrimitiveShapeData;

class CPOIRoomControllerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CPOIRoomControllerGOC);

  CPOIRoomControllerGOC(SGOComponentInfo& info);
  ~CPOIRoomControllerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void BuildPrimitiveShapes();

private:
  // The names are guesses.
  enum ERoomState { kRS_Unloading, kRS_Unloaded, kRS_Loading, kRS_Loaded };

  TFrameSignal::slot mThinkSlot;
  TUniqueId mRoomController;
  TUniqueId mModCon;
  int mIsLoaded;
  int mIsInside;
  ERoomState mState;
  ERoomState mWanted;
  CTransform4f x98_;
  rstl::ncrc_ptr< IPrimitiveShapeData > mShape;
  NTouchableUtils::SShapeTransformData mShapeTransform;
};
CHECK_SIZEOF(CPOIRoomControllerGOC, 0x140);
