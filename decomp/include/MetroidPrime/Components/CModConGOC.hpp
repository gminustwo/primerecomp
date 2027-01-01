#pragma once

#include "Collision/CCollidableObject.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CModConSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CWorldModelSceneNodeProxy.hpp"
#include "Kyoto/Graphics/NModConFormat.hpp"
#include "Kyoto/Physics/NPhysicsTypes.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/intrusive_list_hook.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CModConGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CModConGOC);

  CModConGOC(SGOComponentInfo& info);
  ~CModConGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void AreaMoved(CStateManager& mgr, const CVector3f& offset) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  bool ShouldRender() const;
  void SceneVisibilityChanged(CStateManager& mgr, bool visible);
  void UpdateBeforeRenderState(CStateManager& mgr);
  void UpdateRenderState(const CStateManager& mgr);

  inline void SetShouldRender(bool render) { mShouldRender = render; }

private:
  typedef rstl::single_ptr< CWorldModelSceneNodeProxy, NSceneNodeProxy::graveyard_traits > TWorldModelNodePtr;

  TPhysicsObjectId BuildModConPhysicsObject(CStateManager& mgr, const CTransform4f& xf, const CToken& modCon) const;
  void BuildWorldModels(CStateManager& mgr, const CTransform4f& xf, const CToken& modCon);
  void BuildModConDecals(CStateManager& mgr, const CTransform4f& xf, const CToken& modCon);
  void RemoveModConDecals(CStateManager& mgr);

  TStateSignal::slot mUpdateBeforeRenderStateSlot;
  TRenderStateSignal::slot mUpdateRenderStateSlot;
  TVisibilitySignal::slot mSceneVisibilityChangedSlot;
  rstl::optional_object< CToken > mModCon; // of a CModConData
  rstl::single_ptr< CModConSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mSceneNode;
  TPhysicsObjectId mPhysicsObject;
  bool mInList; // the area's of its kind
  rstl::vector< uint > mDecals;
  bool mDecalsBuilt; // once the area was seen
  bool mShouldRender; // guess: not while the room it stands for is loaded
  rstl::vector< TWorldModelNodePtr > mWorldModels;

public: // the lists of the objects name it
  rstl::intrusive_list_hook< CModConGOC, 0, true > mLinkModCon;
};
CHECK_SIZEOF(CModConGOC, 0x180);
