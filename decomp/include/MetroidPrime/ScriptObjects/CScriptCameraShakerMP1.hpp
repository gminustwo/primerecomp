#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/Cameras/CCameraShakeDataMP1.hpp"
#include "types.h"

class CTransform4f;
class CVector3f;

// Shakes the camera. One that was generated during the game starts at once, and its object goes away.
class CScriptCameraShakerMP1 : public CEntityMP1 {
public:
  CScriptCameraShakerMP1(const CEntityInfoMP1& info, const CCameraShakeDataMP1& shakeData);
  ~CScriptCameraShakerMP1() override;

  void* TypesMatch(int type) const override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

  void SetTranslation(const CVector3f& translation);
  void SetTransform(const CTransform4f& xf);

private:
  bool AddCameraShaker(CStateManager& mgr);

  CCameraShakeDataMP1 mShakeData;
};
CHECK_SIZEOF(CScriptCameraShakerMP1, 0x130);
