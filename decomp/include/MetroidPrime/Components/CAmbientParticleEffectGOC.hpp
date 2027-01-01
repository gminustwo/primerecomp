#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/TPrimitiveShapeList.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/IPrimitiveShapeData.hpp"
#include "types.h"

struct SLdrBoolActionPayload;

class CAmbientParticleEffectGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAmbientParticleEffectGOC);

  CAmbientParticleEffectGOC(SGOComponentInfo& info);
  ~CAmbientParticleEffectGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetDebugDrawEnabled(CStateManager& mgr, const CScriptMsg& msg, const SLdrBoolActionPayload& payload);

  void BeforeThink(CStateManager& mgr, float dt);

  void BuildShapesFromScriptData();
  void RemoveParticlesOlderThanTime(CStateManager& mgr, float seconds);
  // From the effects behind the links with this index.
  void SpawnParticlesAtPositions(CStateManager& mgr, int count, const CVector3f* positions, int index);

  inline const TPrimitiveShapeList& GetShapes() const { return mShapes; } // the name is a guess

private:
  TFrameSignal::slot mBeforeThinkSlot;
  TPrimitiveShapeList mShapes; // where nothing is
  rstl::ncrc_ptr< IPrimitiveShapeData > mSpawnShape;
  float mSpawnVolume;
  float mSpawnRate; // a second
  float mPartOfParticle; // what is less than one
  char xd4_[0x2c]; // never used
};
CHECK_SIZEOF(CAmbientParticleEffectGOC, 0x100);
