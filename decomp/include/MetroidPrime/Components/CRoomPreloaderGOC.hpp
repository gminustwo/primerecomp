#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/intrusive_list_hook.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CGameArea;
class CRoomControllerGOC;

class CRoomPreloaderGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRoomPreloaderGOC);

  CRoomPreloaderGOC(SGOComponentInfo& info);
  ~CRoomPreloaderGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_StartPreload(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartCompleteLoad(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartUnload(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  rstl::ncrc_ptr< const CGameArea > GetArea(const CStateManager& mgr) const;

  rstl::ncrc_ptr< CGameArea > Area(CStateManager& mgr);

  TAreaId GetPreloadAreaId(const CStateManager& mgr) const;

  bool IsTargetRoomFullyLoaded(const CStateManager& mgr) const;

  CRoomControllerGOC* RoomControllerForArea(CStateManager& mgr);

  void LoadArea(CStateManager& mgr, bool preload);

  void UnloadArea(CStateManager& mgr);

private:
  enum EState { kS_None, kS_Preloaded, kS_Loaded }; // the names are guesses

  TFrameSignal::slot mThinkSlot;
  EState mState;

public: // the lists of the objects name it
  rstl::intrusive_list_hook< CRoomPreloaderGOC, 0, true > mLinkRoomPreloader;
};
CHECK_SIZEOF(CRoomPreloaderGOC, 0xc0);
