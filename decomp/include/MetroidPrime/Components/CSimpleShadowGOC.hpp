#pragma once

#include "Kyoto/Graphics/CLight.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Physics/NPhysicsTypes.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/IGameObjectComponentVisitorNc.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethodVisitor.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAnimUserNotify;
class CChar;
class CRenderGOC;
class CSimpleShadowSceneNodeProxy;
class CTransform4f;
class CVector4f;
class IRenderMethod;
class ITouchableGOC;

// A picture of a shadow below an object, on the floors that are there: one for each of them, up to a number.
class CSimpleShadowGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CSimpleShadowGOC);

  CSimpleShadowGOC(SGOComponentInfo& info);
  ~CSimpleShadowGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void PostMovePhysics(CStateManager& mgr, float dt);
  const rstl::ncrc_ptr< CSimpleShadowSceneNodeProxy > GetSimpleShadowNodeProxy() const;
  const CAABox& GetShadowBaseBounds() const;
  const CAABox& GetShadowCastBounds() const;
  const CAABox& GetShadowDrawBounds() const;
  float GetOpacityMax() const;
  const SLightDistanceAttenuation& GetOpacityAttenuation() const;
  float GetSizeScaleMin() const;
  const SLightDistanceAttenuation& GetSizeScaleAttenuation() const;
  float GetDepthBias() const;
  bool ShouldRender() const;

private:
  // A floor and what the shadow meets of it. The names of the fields are guesses.
  struct SBoundedShadowPlane {
    SBoundedShadowPlane(const CPlane& plane, const CAABox& bounds, float distanceSquared);

    CPlane mPlane;
    CAABox mBounds;
    float mDistanceSquared;
  };
  struct SComparePlaneCloseEnough {
    SComparePlaneCloseEnough(const CPlane& plane, float epsilon);
    bool operator()(const SBoundedShadowPlane& other) const;

    const CPlane& mPlane;
    float mEpsilon;
  };
  struct SComparePlaneDistanceSquared {
    bool operator()(const SBoundedShadowPlane& a, const SBoundedShadowPlane& b) const;
  };

  template < typename T >
  class CGetAllComponentsByInterfaceTypeVisitor : public IGameObjectComponentVisitorNc {
  public:
    inline explicit CGetAllComponentsByInterfaceTypeVisitor(rstl::vector< T* >& components) : mComponents(components) {}
    void Visit(CStateManager& mgr, CGameObjectComponent& component) override;

  private:
    rstl::vector< T* >& mComponents;
  };
  class CGetAllRenderMethodsVisitor : public IRenderMethodVisitorNc {
  public:
    CGetAllRenderMethodsVisitor(rstl::vector< IRenderMethod* >& methods);
    void Visit(CStateManager& mgr, IRenderMethod& method) override;

  private:
    rstl::vector< IRenderMethod* >& mMethods;
  };

  void OnLoad(CStateManager& mgr);
  void SetFunctorsActive(CStateManager& mgr, bool active);
  void DisconnectFunctors();
  CAABox CalculateShadowBaseBounds(const CStateManager& mgr);
  CAABox CalculateShadowCastBounds(const CAABox& base) const;
  bool CalculateShadowDrawTransform(const CAABox& draw, const CPlane& plane, CTransform4f& xf) const;
  CVector4f CalculateShadowDrawClipData(const CAABox& draw, const CAABox& bounds);
  void FindCollisionIgnoreId(CStateManager& mgr);
  void FindHelpfulGOC(CStateManager& mgr);
  void LoadShadowAttenuation();
  void RebuildRenderNode(const CStateManager& mgr);
  CAABox CalculateTouchBounds(const CStateManager& mgr) const;
  void DoUserAnimEvent(CStateManager& mgr, const CAnimUserNotify& notify);

  TFrameSignal::slot mPostMovePhysicsSlot;
  rstl::vector< CRenderGOC* > mRenderComponents;
  rstl::vector< IRenderMethod* > mRenderMethods;
  rstl::vector< ITouchableGOC* > mTouchables;
  CChar* mCharacter;
  int mCenterNode; // the shadow is below this one
  SLightDistanceAttenuation mOpacityAttenuation;
  SLightDistanceAttenuation mSizeScaleAttenuation;
  TPhysicsObjectId mCollisionIgnoreId; // its own
  rstl::vector< SBoundedShadowPlane > mPlanes;
  rstl::vector< rstl::ncrc_ptr< CSimpleShadowSceneNodeProxy > > mSceneNodes;
  CAABox mBaseBounds;
  CAABox mCastBounds;
  CAABox mDrawBounds;
  rstl::single_ptr< ISlot > mUserAnimEventSlot; // guess: nothing sets it
  bool mShownByAnimation;
};
CHECK_SIZEOF(CSimpleShadowGOC, 0x180);
