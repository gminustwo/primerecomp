#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/SObjectInfo.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/intrusive_list_hook.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CStateManagerObject;
class IRenderMethod;
class IRenderMethodVisitor;
class IRenderMethodVisitorNc;
struct SLdrEntityProperties;

// The component every game object has: where the object is and which others belong to it.
class CEntityGOC : public CGameObjectComponent {
public:
  struct SGameObjectInfo : NGame::SObjectInfo {
    SGameObjectInfo(const CTransform4f& xf, const CVector3f& scale);
    explicit SGameObjectInfo(const SLdrEntityProperties& properties);
    void UpdateFromNewEntityProperties(const SLdrEntityProperties& properties);

    bool x4c_;
  };
  CHECK_SIZEOF(SGameObjectInfo, 0x50);
  typedef NGame::SObjectInfo SPlacement; // the name from before the real one was known

  enum EEntityFlag : int;
  enum EUpdateIds { kUI_Yes, kUI_No };

  static CEntityGOC* CastToPtr(CGameObjectComponent& component);
  static CEntityGOC* CastToPtr(CGameObjectComponent* component);
  static const CEntityGOC* CastToConstPtr(const CGameObjectComponent& component);
  static const CEntityGOC* CastToConstPtr(const CGameObjectComponent* component);

  CEntityGOC(SGOComponentInfo& info, const SGameObjectInfo& objectInfo);
  ~CEntityGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void* TypesMatch(int type) const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void AreaMoved(CStateManager& mgr, const CVector3f& offset) override;
  void PostAreaMoved(CStateManager& mgr, const CVector3f& offset) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;

  void AddComponentRequest(CStateManager& mgr, CGameObjectComponent& component);
  const CTransform4f& GetTransform() const;
  const CVector3f& GetScale() const;
  CVector3f GetAbsoluteScale() const;
  TAreaId GetAreaId() const;
  const CObjectId& GetAreaAssetId() const;
  TUniqueId GetFirstComponentByComponentType(EGOComponentType type) const;
  TUniqueId GetFirstComponentByInterfaceType(const CStateManagerObject& objects, EComponentInterfaceType type) const;
  void GetAllComponentsByComponentType(EGOComponentType type, rstl::vector< TUniqueId >& out) const;
  void GetAllComponentsByInterfaceType(const CStateManagerObject& objects, EComponentInterfaceType type,
                                       rstl::vector< TUniqueId >& out) const;
  bool HasComponentById(TUniqueId id) const;
  void VisitComponents(CStateManager& mgr, IGameObjectComponentVisitorNc& visitor);
  void VisitComponentsByComponentType(CStateManager& mgr, EGOComponentType type,
                                      IGameObjectComponentVisitorNc& visitor);
  void VisitComponentsByInterfaceType(CStateManager& mgr, EComponentInterfaceType type,
                                      IGameObjectComponentVisitorNc& visitor);

  void CacheComponentVector(const CStateManager& mgr);
  void AddComponentById(CStateManager& mgr, TUniqueId id);
  void RemoveComponentRequest(CStateManager& mgr, TUniqueId id);
  void RemoveComponentById(CStateManager& mgr, TUniqueId id);
  void SetLayerActive(CStateManagerObject& objects, bool active);
  void SetTemplateActive(CStateManagerObject& objects, bool active);
  void SetSelfAndComponentsInEntityLoaded(CStateManagerObject& objects);
  void SendActiveStateEvent(CStateManager& mgr, const NScriptMsg::SOriginator& originator);
  void PoolObject(CStateManager& mgr, const CScriptMsg& msg, EUpdateIds updateIds);

  void AddComponentRenderMethod(CStateManager& mgr, CGameObjectComponent& component, IRenderMethod& method);
  void RemoveComponentRenderMethod(CStateManager& mgr, CGameObjectComponent& component, IRenderMethod& method);
  bool HasRenderMethod() const;
  IRenderMethod* FirstRenderMethod(CStateManager& mgr);
  const IRenderMethod* GetFirstRenderMethod(const CStateManager& mgr) const;
  void VisitRenderMethods(const CStateManager& mgr, IRenderMethodVisitor& visitor) const;
  void VisitRenderMethodsNc(CStateManager& mgr, IRenderMethodVisitorNc& visitor);

  // While someone else keeps the place, it is in a block of its own.
  rstl::intrusive_ptr< NGame::SObjectInfo > CreateGameObjectPtr();
  void RestoreGameObjectPtr(const NGame::SObjectInfo& info);
  inline void ClearHasPathControl() { mFlags &= ushort(~0x40); }
  inline void SetHasPathControl() { mFlags |= 0x40; } // guess: CPathControlGOC sets it

  // The game inlines these; the names are guesses.
  inline SPlacement& Placement() const { return *mPlacement; }
  inline CGameArea* GetArea() const { return mArea; }
  inline void SetIsCreature() { mFlags |= 0x100; } // guess: CCreatureBaseGOC sets it
  inline void ClearIsCreature() { mFlags &= ushort(~0x100); }
  inline bool GetBit9() const { return (mFlags & 0x200) != 0; } // unknown: triggers can look for it
  inline bool IsPlayer() const { return (mFlags & 0x80) != 0; } // guess: the bit tells the player from the AI
  inline bool IsProjectile() const { return (mFlags & 0x800) != 0; }
  inline ushort GetFlags() const { return mFlags; }
  inline bool HasAnyFlag(ushort flags) const { return (mFlags & flags) != 0; }
  inline bool IsProxy() const { return (mFlags & 2) != 0; } // guess: stands for another object
  inline bool IsGenerated() const { return (mFlags & 1) != 0; }
  inline void SetBit9() { mFlags |= 0x200; }
  inline void SetIsProjectile() { mFlags |= 0x800; }
  inline void ClearIsProjectile() { mFlags &= ushort(~0x800); }
  inline void SetHasMountRider() { mFlags |= 0x1000; } // guess: CAnimationMountRiderGOC sets it
  inline void ClearHasMountRider() { mFlags &= ushort(~0x1000); }
  inline void SetHasDeleter() {
    if (!(mFlags & 8)) {
      mFlags |= 8;
    }
  }
  inline void ClearGenerationMode() { mGeneration.mMode = NGeneration::kGM_Unknown0; }
  inline const rstl::vector< EGOComponentType, SScriptAllocator >& GetComponentTypes() const { return mComponentTypes; }
  inline void SetDrivable() { mFlags |= 0x400; } // guess: CDrivableGOC sets it
  inline void SetIsProxy() {
    if (!IsProxy()) {
      mFlags |= 2;
    }
  }
  inline const rstl::vector< TUniqueId, SScriptAllocator >& GetComponentIds() const { return mComponentIds; }
  inline const NGeneration::SGenerationInfo& GetGeneration() const { return mGeneration; }
  inline TTransformSignal& TransformSignal() { return mTransformSignal; }
  inline const CTransform4f& GetAreaTransform() const { return mAreaTransform; }
  inline const CVector3f& GetAreaScale() const { return mAreaScale; }
  inline void SetAreaTransform(const CTransform4f& xf) { mAreaTransform = xf; }

  // These tell the listeners, unless nothing changes.
  inline void SetTransform(const CTransform4f& xf) {
    if (!close_enough(xf, mPlacement->mTransform, skTolerance)) {
      mPlacement->mTransform = xf;
      mPlacement->mTranslation = CVector3f(xf.Get(0, 3), xf.Get(1, 3), xf.Get(2, 3));
      mTransformSignal.Emit(*this);
    }
  }
  inline void SetTranslation(const CVector3f& translation) {
    if (!close_enough(translation, mPlacement->mTranslation, skTolerance)) {
      mPlacement->mTransform.SetTranslation(translation);
      mPlacement->mTranslation = translation;
      mTransformSignal.Emit(*this);
    }
  }
  inline void SetScale(const CVector3f& scale) {
    if (!close_enough(scale, mPlacement->mScale, skTolerance)) {
      mPlacement->mScale = scale;
      mTransformSignal.Emit(*this);
    }
  }

private:
  static constexpr float skTolerance = 1.1920929e-7f; // the name is a guess

  NGame::SObjectInfo* mPlacement; // usually the next one
  SGameObjectInfo mOwnPlacement;
  rstl::vector< TUniqueId, SScriptAllocator > mComponentIds; // the components, and beside them what they are
  rstl::vector< EComponentInterfaceType, SScriptAllocator > mInterfaceTypes;
  rstl::vector< EGOComponentType, SScriptAllocator > mComponentTypes;
  ushort mFlags; // 1: generated during the game
  CGameArea* mArea;
  rstl::growable_reserved_vector< IRenderMethod*, 1 > mRenderMethods;

public: // the lists of the objects name it, and the name is the game's
  rstl::intrusive_list_hook< CEntityGOC, 0, true > mLinkGameObject;

private:
  CTransform4f mAreaTransform; // from the level's file; may be relative to the area's
  CVector3f mAreaScale;
  TTransformSignal mTransformSignal;
  NGeneration::SGenerationInfo mGeneration;

  friend struct SEntityGOCLayout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SEntityGOCLayout {
  CHECK_OFFSETOF(CEntityGOC, mPlacement, 0x40);
  CHECK_OFFSETOF(CEntityGOC, mComponentIds, 0x98);
  CHECK_OFFSETOF(CEntityGOC, mComponentTypes, 0xe8);
  CHECK_OFFSETOF(CEntityGOC, mFlags, 0x110);
  CHECK_OFFSETOF(CEntityGOC, mArea, 0x118);
  CHECK_OFFSETOF(CEntityGOC, mRenderMethods, 0x120);
  CHECK_OFFSETOF(CEntityGOC, mLinkGameObject, 0x150);
  CHECK_OFFSETOF(CEntityGOC, mAreaTransform, 0x160);
  CHECK_OFFSETOF(CEntityGOC, mTransformSignal, 0x1c0);
  CHECK_OFFSETOF(CEntityGOC, mGeneration, 0x2c0);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CEntityGOC, 0x300);
