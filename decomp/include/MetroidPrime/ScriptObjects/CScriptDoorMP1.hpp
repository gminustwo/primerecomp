#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

namespace GenericAnimated {
enum EDoorState { kDS_Open = 1, kDS_Close = 2 }; // of the door's animations; the names are guesses
}

// A door between two rooms. It opens when the room behind it is ready, and tells the camera and its dock.
class CScriptDoorMP1 : public CPhysicsActorMP1 {
public:
  enum EDoorOpenCondition { kDOC_NotReady, kDOC_Loading, kDOC_Ready };

  CScriptDoorMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
                 const CActorParametersMP1& actor, const CVector3f& orbitPos, const CAABox& bounds, bool open,
                 bool projectilesCollide, float animLength, bool ballDoor, bool b);
  ~CScriptDoorMP1() override = default;

  void* TypesMatch(int type) const override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId id, CStateManager& mgr) override;
  void Think(float dt, CStateManager& mgr) override;
  void AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  CVector3f GetOrbitPosition(const CStateManager& mgr) const override;
  EWeaponCollisionResponseTypes GetCollisionResponseType(CStateManager& mgr, const CVector3f& a, const CVector3f& b,
                                                         const CWeaponModeMP1& mode, int attributes) const override;

  rstl::optional_object< CAABox > GetProjectileBounds() const; // where shots stop
  EDoorOpenCondition GetDoorOpenCondition(CStateManager& mgr);
  void OpenDoor(TUniqueId id, CStateManager& mgr);
  void SetDoorAnimation(GenericAnimated::EDoorState state);
  bool IsConnectedToArea(const CStateManager& mgr, TAreaId area) const;
  void ForceClosed(CStateManager& mgr);
  void WindDownFX(float dt); // lets the effects of the last animation run out

  // The game inlines these; the names are the GameCube game's.
  inline bool IsOpen() const { return mIsOpen; }
  inline TUniqueId GetDockId() const { return mDockId; }
  inline bool IsBallDoor() const { return mBallDoor; }

private:
  float mAnimLength;
  float mAnimTime;
  int mAnimation;
  CAABox mBounds;
  TUniqueId mPartner1; // the door that opened this one
  TUniqueId mPartner2; // the door that this one opened
  TUniqueId mPrevDoor;
  TUniqueId mDockId;
  CAABox mModelBounds;
  CVector3f mOrbitOffset;
  bool mClosing : 1;
  bool mWasOpen : 1;
  bool mIsOpen : 1;
  bool mConditionsMet : 1; // it was asked to open and waits for the room
  bool mProjectilesCollide : 1;
  bool mProjectilesCollideClosed : 1; // what the flag before goes back to when the door has closed
  bool mBallDoor : 1;
  bool mDoClose : 1;
  bool mWindDownStarted : 1;
  bool mWindingDown : 1;
  bool mQuietForceClosed : 1; // guess: ForceClosed doesn't send its message
  char x410_[0x30];

  friend struct SScriptDoorMP1Layout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SScriptDoorMP1Layout {
  CHECK_OFFSETOF(CScriptDoorMP1, mAnimLength, 0x3b4);
  CHECK_OFFSETOF(CScriptDoorMP1, mBounds, 0x3c0);
  CHECK_OFFSETOF(CScriptDoorMP1, mModelBounds, 0x3e8);
  CHECK_OFFSETOF(CScriptDoorMP1, x410_, 0x40e);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CScriptDoorMP1, 0x440);
