#pragma once

#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/intrusive_list_hook.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Loads and unloads the room it stands for as those around it ask for it, and passes that on to the rooms next to its own.
class CRoomControllerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRoomControllerGOC);

  CRoomControllerGOC(SGOComponentInfo& info);
  ~CRoomControllerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  // That area's controller, which is in the given area or in one that it lies in; null when there is none.
  static const CRoomControllerGOC* GetRoomControllerForArea(const CStateManager& mgr, const CGameArea& area,
                                                            rstl::rc_ptr< CGameArea > from);
  const CObjectId& GetRoomResourceId() const;

  void OnAction_RequestLoadRoom(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetGlobalAreaAsCurrentArea(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetRoomAsCurrentArea(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RequestActivateRoom(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RequestUnloadIfOrphaned(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RequestRoomMove(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RequestDeactivateRoom(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RequestCancelRoomPreload(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RequestPreloadRoom(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RequestUnloadRoom(CStateManager& mgr, const CScriptMsg& msg);
  void RequestLoadRoom(CStateManager& mgr);
  void RequestUnloadRoom(CStateManager& mgr);
  bool GetAreaLoaded(const CStateManager& mgr) const;
  bool GetAreaUnloaded(const CStateManager& mgr) const;
  void RequestPreloadRoom(CStateManager& mgr);

  void AddOcclusionPortal(TUniqueId id);
  enum EUnloadAreaType { kUAT_Preloaded, kUAT_Loaded }; // names are guesses

  void CacheNeighboringRoomIds(CStateManager& mgr);
  void ChangeGameObjectSmallListResidence(CStateManager& mgr, bool in);
  void SetAreaLoadingCallbackForState(CStateManager& mgr);
  TAreaId LoadArea(CStateManager& mgr);
  TAreaId PreloadArea(CStateManager& mgr);
  void UnloadArea(CStateManager& mgr);
  bool HasOcclusionPortals() const;
  bool AreAnyOcclusionPortalsVisible(const CStateManager& mgr) const;
  TAreaId GetAreaId(const CStateManager& mgr) const;
  void AreaStateChangedCallback(CStateManager& mgr, CGameArea& area, const NGameArea::EAreaStateChange change);
  void OnBeginAreaLoadingCallback(CStateManager& mgr, CGameArea& area);
  rstl::ncrc_ptr< const CGameArea > GetArea(const CStateManager& mgr) const;
  rstl::ncrc_ptr< CGameArea > Area(CStateManager& mgr);
  const CTransform4f& GetRoomTransform() const;
  void GetNeighborAreaAssetIds(const CStateManager& mgr, rstl::vector< CObjectId >& out) const;
  void LoadNeighborAreas(CStateManager& mgr, EAreaLoadType type);
  void UnloadNeighborAreas(CStateManager& mgr, EUnloadAreaType type);

private:
  // How far it has asked the rooms around its own to load. The names are guesses.
  enum ENeighborState { kNS_None, kNS_Preloaded, kNS_Loaded };

  inline void AddToList(CStateManager& mgr);
  inline void RemoveFromList();
  inline void LoadAsRequested(CStateManager& mgr);
  inline void QueueToNeighbors(NScriptMsg::EScriptAction action) const;

  int mLoadRequests;
  int mPreloadRequests;
  bool mHasLoadingCallback;
  bool mHasStateCallback;
  ENeighborState mNeighborState;
  rstl::vector< TUniqueId > mOcclusionPortals;
  bool mInList;
  rstl::vector< TUniqueId > mNeighbors; // the controllers of the rooms next to it

public: // the lists of the objects name it
  rstl::intrusive_list_hook< CRoomControllerGOC, 0, true > mLinkRoomController;
};
CHECK_SIZEOF(CRoomControllerGOC, 0xc0);
