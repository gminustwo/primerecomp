#pragma once

#include "Collision/CMaterialFilterMP1.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAnimDataMP1;
class CCollisionActorMP1;
class CMaterialListMP1;
class CSegId;
class CStateManager;
struct SJointCollisionDescriptionMP1; // 0x50 bytes; the actor's id at 0x48

// Keeps one collision actor on each of some of a creature's bones.
class CCollisionActorManagerMP1 {
public:
  enum EUpdateOptions { kUO_ObjectSpace, kUO_WorldSpace }; // as in the GameCube game

  CCollisionActorManagerMP1(CStateManager& mgr, TUniqueId owner, TAreaId area,
                            const rstl::vector< SJointCollisionDescriptionMP1 >& descriptions,
                            bool active);
  ~CCollisionActorManagerMP1();

  static CTransform4f GetWRLocatorTransform(const CAnimDataMP1& anim, CSegId id,
                                            const CTransform4f& world, const CTransform4f& scale);
  void Update(float dt, CStateManager& mgr, EUpdateOptions options);
  void SetPhysicsActive(CStateManager& mgr, bool active);
  void Destroy(CStateManager& mgr);
  bool GetActive() const;
  void SetActive(CStateManager& mgr, bool active);
  void AddMaterialList(CStateManager& mgr, const CMaterialListMP1& list);
  void RemoveMaterialList(CStateManager& mgr, const CMaterialListMP1& list);
  uint GetNumCollisionActors() const;
  const SJointCollisionDescriptionMP1& GetCollisionDescFromIndex(uint index) const;
  int GetCollisionDescIndexFromUniqueId(TUniqueId id) const;
  rstl::optional_object< CVector3f >
  GetCollisionActorOffsetFromLocatorPosition(const CStateManager& mgr, CSegId id) const;
  void ProcessAIUpdateDisabled(CStateManager& mgr);
  bool GetPhysicsActive() const;
  inline TUniqueId GetOwnerId() const { return mOwnerId; }
  CMaterialFilterMP1 GetMaterialFilter(const CStateManager& mgr) const;
  void SetMaterialFilter(CStateManager& mgr, const CMaterialFilterMP1& filter);

private:
  static void MoveActor(float dt, CStateManager& mgr, CCollisionActorMP1& actor, const CVector3f& origin);

  rstl::vector< SJointCollisionDescriptionMP1 > mDescriptions;
  TUniqueId mOwnerId;
  bool mActive;
  bool mDestroyed;
  bool mPhysicsActive;
};
CHECK_SIZEOF(CCollisionActorManagerMP1, 0x18);
