#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/Cameras/NCameraTarget.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CGameCamera;
class IPhysicsGOC;
struct SLdrCappedCylinderShapeData;

// What the engine's cameras look at.
class ICameraTargetGOC : public CGameObjectComponent {
public:
  enum ELookAtPositionFlags : int {
    kLAPF_OnGround,     // guess: the height of the floor below
    kLAPF_EntityOrigin, // guess
    kLAPF_Last,
  };
  typedef rstl::enum_bit_field< ELookAtPositionFlags, uchar, kLAPF_Last > TLookAtPositionFlags;

  // The names are guesses. The first two are what a camera frames first.
  enum ETargetPriority : int {
    kTP_Invalid = -1,
    kTP_Player,
    kTP_Primary,
    kTP_None,
    kTP_Secondary,
    kTP_Generated, // the name is a guess, as the others
  };

  // The game inlines this; the name is a guess.
  static inline const ICameraTargetGOC* CastInterface(const CGameObjectComponent* component) {
    if (component != nullptr && component->GetInterfaceType() != EComponentInterfaceType(0x7aa90231)) {
      return nullptr;
    }
    return static_cast< const ICameraTargetGOC* >(component);
  }
  static inline ICameraTargetGOC* CastInterface(CGameObjectComponent* component) {
    return const_cast< ICameraTargetGOC* >(CastInterface(const_cast< const CGameObjectComponent* >(component)));
  }

  static rstl::optional_object< CAABox >
  BuildOptionalBounds(const ICameraTargetGOC& target, const SLdrCappedCylinderShapeData& shape);

  ICameraTargetGOC(SGOComponentInfo& info);
  ~ICameraTargetGOC() override;
  EComponentInterfaceType GetInterfaceType() const override;
  virtual void Reset(const CStateManager& mgr) = 0;
  virtual void Update(const CStateManager& mgr, float dt) = 0;
  virtual bool ShouldResetPreviousPosition() const = 0;
  virtual bool WasMovementInputDriven(const CStateManager& mgr) const = 0;
  virtual CVector3f GetLookAtPosition(const CStateManager& mgr, const CGameCamera& camera) const = 0;
  virtual CVector3f GetLookAtPositionWithFlags(const CStateManager& mgr,
                                               TLookAtPositionFlags flags) const = 0;
  virtual rstl::optional_object< CVector3f >
  GetOrbitLookAtPosition(const CStateManager& mgr) const = 0;
  virtual const CTransform4f& GetTransform(const CStateManager& mgr) const = 0;
  virtual rstl::optional_object< CAABox > GetBounds(const CStateManager& mgr) const = 0;
  virtual rstl::optional_object< CAABox > GetLocalSpaceBounds(const CStateManager& mgr) const = 0;
  virtual ETargetPriority GetTargetPriority(const CStateManager& mgr) const = 0;
  virtual const NCameraTarget::CTargetMotion& GetTargetMotion() const = 0;
  virtual const IPhysicsGOC* GetPhysicsGOC(const CStateManager& mgr) const = 0;
  virtual const ICameraTargetGOC* GetMasterCameraTargetGOC(const CStateManager& mgr) const = 0;
  virtual CVector3f GetSurfaceNormal(const CStateManager& mgr) const = 0;
  virtual void AddReference() = 0;
  virtual void RemoveReference(CStateManager& mgr) = 0;
  virtual bool HasReferences() const = 0;
  virtual bool ShouldBreakoutOfFreelook(const CStateManager& mgr) const = 0;
  virtual bool IsConsideredOnGround(const CStateManager& mgr, float& height) const = 0;
  virtual CVector3f GetDesiredCameraHeading(const CStateManager& mgr) const = 0;
  virtual CVector3f
  GetDesiredLookAheadDirection(const CStateManager& mgr,
                               NCameraTarget::EIncludePlatformMotion platform,
                               NCameraTarget::EIncludeVerticalMovement vertical) const = 0;
};
