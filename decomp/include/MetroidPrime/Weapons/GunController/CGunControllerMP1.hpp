#pragma once

#include "MetroidPrime/Weapons/GunController/CGSComboFireMP1.hpp"
#include "MetroidPrime/Weapons/GunController/CGSFidgetMP1.hpp"
#include "MetroidPrime/Weapons/GunController/CGSFreeLookMP1.hpp"
#include "types.h"

class CEntityMP1;
class CModelDataMP1;
class CStateManager;

// Runs the states of a gun model's animation. The fields' names are the GameCube game's.
class CGunControllerMP1 {
public:
  enum EGunState {
    kGS_Inactive,
    kGS_Default,
    kGS_FreeLook,
    kGS_ComboFire,
    kGS_Idle,
    kGS_Fidget,
    kGS_Struck,
    kGS_BigStrike
  };

  explicit CGunControllerMP1(CModelDataMP1& modelData);

  void EnterFreeLook(CStateManager& mgr, int gunId, CEntityMP1& entity, int setId);
  void EnterComboFire(CStateManager& mgr, int gunId, CEntityMP1& entity);
  void EnterFidget(CStateManager& mgr, int type, int gunId, int animSet, CEntityMP1& entity);
  void EnterStruck(CStateManager& mgr, float angle, bool bigStrike, bool notInFreeLook,
                   CEntityMP1& entity);
  void LoadFidgetAnimAsync(CStateManager& mgr, int type, int gunId, int animSet);
  bool Update(float dt, CStateManager& mgr, CEntityMP1& entity);
  void EnterIdle(CStateManager& mgr, CEntityMP1& entity);
  void ReturnToDefault(CStateManager& mgr, CEntityMP1& entity, float dt, bool setState);
  void ReturnToBasePosition(CStateManager& mgr, CEntityMP1& entity);
  void Reset();

  inline CGSFidgetMP1& Fidget() { return mFidget; }
  inline EGunState GetGunState() const { return mGunState; }
  inline bool IsComboOver() const { return mComboFire.IsComboOver(); }
  inline int GetFreeLookSetId() const { return mFreeLook.GetSetId(); }

private:
  CModelDataMP1& mModelData;
  CGSFreeLookMP1 mFreeLook;
  CGSComboFireMP1 mComboFire;
  CGSFidgetMP1 mFidget;
  EGunState mGunState;
  int mCurAnimId;
  bool mAnimDone : 1;
  bool mEnteredComboFire : 1;

  friend struct SGunControllerMP1Layout;
};
CHECK_SIZEOF(CGunControllerMP1, 0x68);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SGunControllerMP1Layout {
  CHECK_OFFSETOF(CGunControllerMP1, mFidget, 0x38);
  CHECK_OFFSETOF(CGunControllerMP1, mGunState, 0x58);
};
#pragma clang diagnostic pop
