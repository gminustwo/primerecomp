#pragma once

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/NGameAreaMP1.hpp"
#include "types.h"

class CGameArea;

namespace NGameArea {
enum EAreaStateChange : int;
} // namespace NGameArea

// What a room looks like from inside. The names are the GameCube game's.
class CScriptAreaAttributesMP1 : public CEntityMP1 {
public:
  enum EPhazonDamageType { kPDT_None, kPDT_Blue, kPDT_Orange };

  CScriptAreaAttributesMP1(const CEntityInfoMP1& info, bool showSkybox, NGameAreaMP1::EEnvFxType envFx,
                           float envFxDensity, float envFxOpacity, float thermalHeat, float xrayLight,
                           float worldLightingLevel, const CObjectId& skybox, EPhazonDamageType phazon);
  ~CScriptAreaAttributesMP1() override {}
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

  void AreaStateChangedCallback(CStateManager& mgr, CGameArea& area, const NGameArea::EAreaStateChange change);
  void SetEnvFX(CStateManager& mgr);

  inline NGameAreaMP1::EEnvFxType GetEnvFxType() const { return mEnvFx; }
  inline float GetThermalHeat() const { return mThermalHeat; }
  inline float GetXrayLight() const { return mXrayLight; }
  inline float GetWorldLightingLevel() const { return mWorldLightingLevel; }
  inline EPhazonDamageType GetPhazonType() const { return mPhazon; }

private:
  bool mShowSkybox;
  NGameAreaMP1::EEnvFxType mEnvFx;
  float mEnvFxDensity;
  float mEnvFxOpacity;
  float mThermalHeat;
  float mXrayLight;
  float mWorldLightingLevel;
  CObjectId mSkybox;
  EPhazonDamageType mPhazon;
};
CHECK_SIZEOF(CScriptAreaAttributesMP1, 0x48);
