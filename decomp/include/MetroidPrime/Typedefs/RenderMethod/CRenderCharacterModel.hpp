#pragma once

#include "MetroidPrime/ScriptLoader/SLdrRenderCharacterModel.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderMethodAnim.hpp"

class CCoordsNoScale;
class CPhysicsObject;

class CRenderCharacterModel : public CRenderMethodAnim {
public:
  CRenderCharacterModel(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CRenderCharacterModel() override;

  TYPEDEF_CLASS(RenderCharacterModel);

  void Create(CStateManager& mgr, CGameObjectComponent& component, const SLdrModelLightingData& lighting,
              const rstl::ncrc_ptr< CSceneProxy >& scene) override;
  void UpdateRenderState(const CStateManager& mgr) override;
  const TSLdrVector< SLdrMaterialDataOverride >& GetMaterialDataOverride() const override;
  CRenderCharacterModel* AsRenderCharacterModel() override;
  const CRenderCharacterModel* GetAsRenderCharacterModel() const override;
  void AnimationThink(CStateManager& mgr, float dt) override;
  void InitializeAnimationStates() override;
  const rstl::string& GetScriptedParamDatabaseName(int database) const override;

  // These two are not virtual; the names of the base's are longer.
  CChar* Char();
  const CChar* GetChar() const;
  // Whether there was one to show.
  bool RestoreDefaultModel();
  bool SelectModel(const CStateManager& mgr, const rstl::string& name);
  bool SelectModelByNameHashCRC(uint name);
  bool SelectModelByIndex(int model);
  void AnimMovement(CStateManager& mgr);
  void ApplyAnimMovementToPhysics(const CStateManager& mgr, CPhysicsObject& physics, const CCoordsNoScale& movement,
                                  uchar parts);

private:
  const SLdrRenderCharacterModel& GetData() const {
    return static_cast< const SLdrRenderCharacterModel& >(*mProperties);
  }

  // What the animation moves; the names are guesses.
  enum EMovementPart { kMP_Rotation = 1, kMP_Translation = 4 };

  inline bool SelectExistingModel(int model);

  bool mMoves;
};
CHECK_SIZEOF(CRenderCharacterModel, 0x200);
