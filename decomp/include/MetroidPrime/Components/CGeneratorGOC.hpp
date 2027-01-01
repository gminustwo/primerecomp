#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrDeleteMySetAfterOneShotsActionPayload;

class CGeneratorDeleterGOC;

class CGeneratorGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CGeneratorGOC);

  CGeneratorGOC(SGOComponentInfo& info, const CGuid& deleterId);
  ~CGeneratorGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;

  void OnAction_DeleteMySetAfterOneShots(CStateManager& mgr, const CScriptMsg& msg,
                                         const SLdrDeleteMySetAfterOneShotsActionPayload& payload);
  void OnAction_DeleteGenerated(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RemoveSenderAsOneShot(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DeleteMySet(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Generate(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_AddSenderAsOneShot(CStateManager& mgr, const CScriptMsg& msg);

  static NScriptMsg::EScriptAction GetGenerateAction();
  void CacheObjectEditorIds();
  void CreatePooledSets(CStateManager& mgr);
  void GenerateObjects(CStateManager& mgr, const NScriptMsg::SOriginator& originator, rstl::vector< TUniqueId >& out);
  void GetTargetTransforms(CStateManager& mgr, const NScriptMsg::SOriginator& originator, int count,
                           rstl::growable_reserved_vector< CTransform4f, 16 >& out) const;
  void GenerateObjectsInternal_Pooled(CStateManager& mgr, const rstl::vector< CGuid >& ids,
                                      const rstl::growable_reserved_vector< CTransform4f, 16 >& places,
                                      const NScriptMsg::SOriginator& originator, rstl::vector< TUniqueId >& out);
  void GenerateObjectsInternal(CStateManager& mgr, const rstl::vector< CGuid >& ids,
                               const rstl::growable_reserved_vector< CTransform4f, 16 >& places,
                               const NScriptMsg::SOriginator& originator, rstl::vector< TUniqueId >& out, bool x);
  rstl::optional_object< CVector3f > CalculateFacingTarget(CStateManager& mgr, bool& horizontally);
  void SendActiveStateEvents(CStateManager& mgr, const NScriptMsg::SOriginator& originator,
                             const rstl::memory_array< const TUniqueId >& set);
  void CreateDeleterIfNecessary(CStateManager& mgr, const NGeneration::SGenerateOptions& options,
                                const rstl::memory_array< const TUniqueId >& set);
  void MakeObjectsTemplateRelative(CStateManager& mgr, const rstl::growable_reserved_vector< CTransform4f, 16 >& places,
                                   const rstl::vector< TUniqueId >& set);
  void DeleteGenerated(CStateManager& mgr);
  CGeneratorDeleterGOC* CreateDeleter(CStateManager& mgr, const NGeneration::SGenerateOptions& options,
                                      const rstl::memory_array< const TUniqueId >& set);
  bool RemapConnectionsToDeleter(CStateManager& mgr, const rstl::memory_array< const TUniqueId >& set,
                                 TUniqueId deleterId);
  bool RemapDeleterConnections(const CStateManager& mgr, rstl::vector< SConnection, SScriptAllocator >& connections,
                               TUniqueId deleterId);
  void GetGeneratedObjects(CStateManager& mgr, rstl::vector< TUniqueId >& out) const;
  bool HasActiveDeleter(const CStateManager& mgr) const;
  void NotifyDeleterEnteringPool(TUniqueId id);

private:
  // What the properties ask for. The name is a guess.
  inline NGeneration::SGenerateOptions MakeOptions(CStateManager& mgr, const NScriptMsg::SOriginator& originator,
                                                   ushort generation, NGeneration::EGenerationMode mode, bool x8a);

  CGuid mDeleterId;
  rstl::vector< CGuid > mObjects;                                  // what it makes copies of
  rstl::growable_reserved_vector< TUniqueId, 32 > mPooledDeleters; // of the sets that wait to be used again
  ushort mGeneration;
  bool x10a_; // SGenerateOptions::x89_
};
CHECK_SIZEOF(CGeneratorGOC, 0x140);
