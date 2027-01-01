#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/NGameAreaMP1.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGameArea;

// The place where two rooms meet: the player who crosses its plane is in the other one.
class CScriptDockMP1 : public CPhysicsActorMP1 {
public:
  enum EDockState { kDS_InSourceRoom, kDS_PlayerTouched, kDS_EnterNextArea, kDS_InNextRoom }; // the GameCube game's

  CScriptDockMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CVector3f& scale, CGuid dockId, TAreaId area,
                 CObjectId otherArea, int dockNumber, const rstl::vector< CVector3f, SScriptAllocator >& plane, bool a,
                 bool b);
  ~CScriptDockMP1() override;

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId id, CStateManager& mgr) override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& actor, CStateManager& mgr) override;

  void AreaLoaded(CStateManager& mgr);
  void AreaUnloaded(CStateManager& mgr);
  static void SetAreaOcclusionState(CStateManager& mgr, NGameAreaMP1::EOcclusionState state, CGameArea& area);
  void UpdateAreaActivateFlags(CStateManager& mgr);

  TAreaId GetCurrentConnectedAreaId(const CStateManager& mgr) const;
  const CObjectId& GetCurrentConnectedAreaAssetId() const;
  bool HasPointCrossedDock(const CVector3f& point) const;
  const rstl::reserved_vector< CVector3f, 4 >& GetDockPlanePoints() const;
  CPlane GetDockPlane() const;

  inline TAreaId GetArea() const { return mArea; } // the GameCube game's name
  inline const CObjectId& GetConnectedAreaAssetId() const { return mConnectedArea; } // the name is a guess

private:
  int mDockNumber;
  TAreaId mArea;
  EDockState mDockState;
  bool mDockReferenced;
  bool mAreaPostConstructed;
  CGuid mDockId;
  CObjectId mConnectedArea;
  rstl::reserved_vector< CVector3f, 4 > mPlanePoints;
  bool mLoadConnected; // these four are guesses
  bool mShouldLoadOther;
  bool mWorksInCinematics;
  bool mReloadConnected;
  char x41c_[0x24]; // nothing of the class uses it

  friend struct SScriptDockMP1Layout;
};
CHECK_SIZEOF(CScriptDockMP1, 0x440);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SScriptDockMP1Layout {
  CHECK_OFFSETOF(CScriptDockMP1, mDockNumber, 0x3b4);
  CHECK_OFFSETOF(CScriptDockMP1, mDockId, 0x3c4);
  CHECK_OFFSETOF(CScriptDockMP1, mConnectedArea, 0x3d4);
  CHECK_OFFSETOF(CScriptDockMP1, mPlanePoints, 0x3e4);
  CHECK_OFFSETOF(CScriptDockMP1, mLoadConnected, 0x418);
};
#pragma clang diagnostic pop
