#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/Weapons/GunController/CGunControllerMP1.hpp"
#include "MetroidPrime/Weapons/GunController/SamusGun.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CEntityMP1;
class CStateManager;
class CTransform4f;
class CVector3f;
class IMP1EntityBaseGOC;

// The animation that moves the whole arm cannon.
class CGunMotionMP1 {
public:
  CGunMotionMP1(CStateManager& mgr, IMP1EntityBaseGOC& owner, const CObjectId& ancsId,
                const CVector3f& scale);
  ~CGunMotionMP1();

  void LoadAnimations();
  bool PlayPasAnim(SamusGun::EAnimationState state, CStateManager& mgr, CEntityMP1& entity,
                   float angle, bool bigStrike);
  void Update(float dt, CStateManager& mgr, CEntityMP1& entity);
  void Draw(const CStateManager& mgr, const CTransform4f& xf) const;
  void ReturnToDefault(CStateManager& mgr, CEntityMP1& entity, bool setState);
  void SetCurrentAreaId(CStateManager& mgr, TAreaId area);
  int GetFreeLookSetId() const;
  void BasePosition(bool bigStrikeReset);
  void EnterFidget(CStateManager& mgr, SamusGun::EFidgetType type, int animSet,
                   CEntityMP1& entity);

  inline const CModelDataMP1& GetModelData() const { return mModelData; }
  inline CModelDataMP1& ModelData() { return mModelData; }
  inline CGunControllerMP1& GunController() { return mGunController; }
  inline bool IsAnimPlaying() const { return mAnimPlaying; }
  inline bool GetX141() const { return x141_; } // a placeholder

private:
  CModelDataMP1 mModelData;
  CGunControllerMP1 mGunController;
  rstl::vector< CToken > mAnims; // always empty
  bool mAnimPlaying : 1;
  bool x141_;
};
CHECK_SIZEOF(CGunMotionMP1, 0x148);
