#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CStreamedGeometrySceneNodeProxy.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// The beam a drone burns the player with. Its light went with the GameCube game.
class CDroneLaserMP1 : public CActorMP1 {
public:
  CDroneLaserMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf,
                 CObjectId particle);
  ~CDroneLaserMP1() override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void CalculateRenderBounds() override;
  void AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;

  void SetWallIntersection(CStateManager& mgr, const CVector3f& pos, const CVector3f& direction);
  void RenderBeam(uint subdivisions, float radius, const CColor4f& color, bool additive) const;

private:
  NEffectUtils::SExternalDataHelper mParticleData; // 0x1e8
  CVector3f mWallIntersection;                     // 0x220
  TLockedToken< CGenDescription > mBeamDesc;       // 0x230
  rstl::single_ptr< CElementGen > mBeamParticle;   // 0x248
  rstl::single_ptr< CStreamedGeometrySceneNodeProxy, NSceneNodeProxy::graveyard_traits > mGeometry;

  friend struct SDroneLaserMP1Layout;
};
CHECK_SIZEOF(CDroneLaserMP1, 0x280);

struct SDroneLaserMP1Layout {
  CHECK_OFFSETOF(CDroneLaserMP1, mWallIntersection, 0x220);
  CHECK_OFFSETOF(CDroneLaserMP1, mBeamDesc, 0x230);
  CHECK_OFFSETOF(CDroneLaserMP1, mGeometry, 0x250);
};
