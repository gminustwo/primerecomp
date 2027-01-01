#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/EScriptLink.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/SGOComponentInstanceData.hpp"
#include "MetroidPrime/ScriptLoader/SGOComponentProperties.hpp"
#include "MetroidPrime/ScriptTypes.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CEntityGOC;
class CGameArea;
class CScriptMsg;
class CStateManager;
class CStateManagerObject;
class CValidConnectionPredicate;
class CVector3f;
class IGameObjectComponentVisitorNc;
struct SGOComponentInfo;

namespace NScriptMsg {
struct SOriginator;
} // namespace NScriptMsg

// In NGOCIter.hpp.
namespace NGOCIter {
class CConnectedObjectRange;
class CLinkedComponentRange;
class CLinkedComponentsPrioritizedRange;
class CLinkedObjectRange;
class CLinkedRepresentativeObjectRange;
template < typename Range >
class TRangeWrapper;
} // namespace NGOCIter

// Four bytes each, opaque here.
enum EGOComponentType : int;
enum EComponentInterfaceType : int;

// A piece of a game object. Remastered builds its objects from these: a CEntityGOC and the
// components that belong to it, each with an id of its own.
class alignas(64) CGameObjectComponent {
public:
  // Where a new component belongs. The names of the fields are guesses.
  struct SCreateInfo {
    enum EIsGeneratedObject { kIGO_No, kIGO_Yes };
    enum EIsLayerActive { kILA_No, kILA_Yes };
    enum EIsAreaRelativeTransform { kIART_No, kIART_Yes };

    SCreateInfo(TUniqueId entityId, TUniqueId x4, const NGeneration::SGenerationInfo& generation, CGameArea& area,
                EIsGeneratedObject generated, EIsLayerActive layerActive, EIsAreaRelativeTransform areaRelative);
    SCreateInfo(TUniqueId entityId, const SCreateInfo& other);

    TUniqueId mEntityId;
    TUniqueId x4_;
    NGeneration::SGenerationInfo mGeneration;
    CGameArea* mArea;
    bool mGenerated;
    bool mLayerActive;
    bool mAreaRelative;
  };
  CHECK_SIZEOF(SCreateInfo, 0x38);
  struct SEntityLoadedInfo {
    SEntityLoadedInfo();
  };

  // How far it has come; the game has only numbers.
  enum ELoadState {
    kLS_Constructed,
    kLS_Created,
    kLS_EntityLoaded,
    kLS_AreaLoaded,
    kLS_InGraveyard, // deleted, but still in memory
    kLS_Pooled
  };

  static void DestroyComponent(CGameObjectComponent& component);

  CGameObjectComponent(SGOComponentInfo& info);
  virtual ~CGameObjectComponent();
  virtual EGOComponentType GetComponentType() const = 0;
  virtual EComponentInterfaceType GetInterfaceType() const = 0;
  virtual void* TypesMatch(int type) const;
  virtual void Create(CStateManager& mgr, const SCreateInfo& info);
  virtual void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info);
  virtual void AreaEntitiesLoaded(CStateManager& mgr);
  virtual void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) = 0;
  virtual void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) = 0;
  virtual void AreaMoved(CStateManager& mgr, const CVector3f& offset);
  virtual void PostAreaMoved(CStateManager& mgr, const CVector3f& offset);
  virtual void AreaLoadedCallback(CStateManager& mgr);
  virtual NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                                       const NGeneration::SGenerateOptions& options);
  virtual void ConnectAreaFunctorsInternal(CStateManager& mgr);

  void OnAction_ActivateComponent(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ActivateGameObject(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DeactivateComponent(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DeactivateGameObject(CStateManager& mgr, const CScriptMsg& msg);

  void ConnectAreaFunctors(CStateManager& mgr);
  void IncrementUniqueIdVersion(CStateManagerObject& objects);

  bool IsActive() const;
  CEntityGOC* GetEntityGOC() const;
  const TUniqueId& GetEntityUniqueId() const;
  const NGeneration::SGenerationInfo& GetGenerationInfo() const;

  // To change them: the level's data may be shared.
  SConnectionList& ConnectionListOwnedCopy();
  SScriptLinkList& LinkListOwnedCopy();

  // Tells everyone connected to the event.
  void QueueScriptMsgs(NScriptMsg::EScriptEvent event, const CStateManager& mgr);
  void QueueScriptMsgs(NScriptMsg::EScriptEvent event, const CStateManager& mgr,
                       const NScriptMsg::SOriginator& originator);
  void QueueScriptMsgs(NScriptMsg::EScriptEvent event, const CStateManager& mgr,
                       const NScriptMsg::SOriginator& originator,
                       const rstl::rc_ptr< const SLdrActionPayload >& payload);
  void QueueScriptMsgs(NScriptMsg::EScriptEvent event, const CStateManager& mgr,
                       const rstl::rc_ptr< const SLdrActionPayload >& payload);
  void QueueScriptMessagesForConnection(const CStateManager& mgr, const SConnection& connection,
                                        const rstl::rc_ptr< const SLdrActionPayload >& payload,
                                        const NScriptMsg::SOriginator& originator);
  void QueueScriptMsg(const CScriptMsg& msg);
  void QueueScriptMsgToSelf(NScriptMsg::EScriptAction action,
                            const rstl::rc_ptr< const SLdrActionPayload >& payload);
  void QueueScriptMsgToGameObject(NScriptMsg::EScriptAction action,
                                  const rstl::rc_ptr< const SLdrActionPayload >& payload);

  // What its connections lead to.
  bool HasConnectedEvent(NScriptMsg::EScriptEvent event) const;
  bool HasConnectedObject(const CStateManagerObject& objects, NScriptMsg::EScriptEvent event,
                          NScriptMsg::EScriptAction action) const;
  bool HasConnectedObject_if(const CStateManagerObject& objects, NScriptMsg::EScriptEvent event,
                             NScriptMsg::EScriptAction action, const CValidConnectionPredicate& predicate) const;
  TUniqueId FindConnectedObject(const CStateManagerObject& objects, NScriptMsg::EScriptEvent event,
                                NScriptMsg::EScriptAction action) const;
  TUniqueId FindConnectedObject_if(const CStateManagerObject& objects, NScriptMsg::EScriptEvent event,
                                   NScriptMsg::EScriptAction action,
                                   const CValidConnectionPredicate& predicate) const;
  void FindConnectedObjects(const CStateManagerObject& objects, NScriptMsg::EScriptEvent event,
                            NScriptMsg::EScriptAction action, rstl::vector< TUniqueId >& out) const;
  void FindConnectedObjects_if(const CStateManagerObject& objects, NScriptMsg::EScriptEvent event,
                               NScriptMsg::EScriptAction action, const CValidConnectionPredicate& predicate,
                               rstl::vector< TUniqueId >& out) const;
  uint BuildConnectedUniqueObjectCount(const CStateManagerObject& objects, NScriptMsg::EScriptEvent event,
                                       NScriptMsg::EScriptAction action) const;
  SConnectionRange GetConnectionRange(NScriptMsg::EScriptEvent event, ETypedefInterfaceType type) const;
  NGOCIter::CConnectedObjectRange ConnectedObjectRange(const CStateManagerObject& objects,
                                                       NScriptMsg::EScriptEvent event,
                                                       NScriptMsg::EScriptAction action,
                                                       const CValidConnectionPredicate* predicate) const;
  NGOCIter::TRangeWrapper< NGOCIter::CConnectedObjectRange >
  ConnectedObjectRangeWithData(const CStateManagerObject& objects, NScriptMsg::EScriptEvent event,
                               NScriptMsg::EScriptAction action, const CValidConnectionPredicate* predicate) const;

  // What its links lead to.
  bool HasLink(NScriptMsg::EScriptLink link) const;
  bool HasLinkedObject(const CStateManagerObject& objects, NScriptMsg::EScriptLink link) const;
  bool HasLinkedObject_if(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                          const CValidConnectionPredicate& predicate) const;
  TUniqueId FindLinkedObject(const CStateManagerObject& objects, NScriptMsg::EScriptLink link) const;
  TUniqueId FindLinkedObject_if(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                                const CValidConnectionPredicate& predicate) const;
  TUniqueId FindOneLinkedObject(const CStateManagerObject& objects, NScriptMsg::EScriptLink link) const;
  TUniqueId FindOneLinkedObject_if(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                                   const CValidConnectionPredicate& predicate) const;
  void FindLinkedObjects(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                         rstl::vector< TUniqueId >& out) const;
  void FindLinkedObjects(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                         rstl::growable_reserved_vector< TUniqueId, 32 >& out) const;
  void FindLinkedObjects_if(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                            const CValidConnectionPredicate& predicate, rstl::vector< TUniqueId >& out) const;
  void FindLinkedObjects_if(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                            const CValidConnectionPredicate& predicate,
                            rstl::growable_reserved_vector< TUniqueId, 32 >& out) const;
  void FindLinkedRepresentativeObjects(const CStateManager& mgr, NScriptMsg::EScriptLink link,
                                       rstl::vector< TUniqueId >& out) const;
  void FindLinkedRepresentativeObjects_if(const CStateManager& mgr, NScriptMsg::EScriptLink link,
                                          const CValidConnectionPredicate& predicate,
                                          rstl::vector< TUniqueId >& out) const;
  uint BuildLinkedUniqueObjectCount(const CStateManagerObject& objects, NScriptMsg::EScriptLink link) const;
  uint BuildLinkedEditorIdCount(NScriptMsg::EScriptLink link) const;
  NGOCIter::CLinkedObjectRange LinkedObjectRange(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                                                 const CValidConnectionPredicate* predicate) const;
  NGOCIter::TRangeWrapper< NGOCIter::CLinkedObjectRange >
  LinkedObjectRangeWithData(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                            const CValidConnectionPredicate* predicate) const;
  NGOCIter::CLinkedRepresentativeObjectRange
  LinkedRepresentativeObjectRange(const CStateManager& mgr, NScriptMsg::EScriptLink link,
                                  const CValidConnectionPredicate* predicate) const;
  NGOCIter::TRangeWrapper< NGOCIter::CLinkedRepresentativeObjectRange >
  LinkedRepresentativeObjectRangeWithData(const CStateManager& mgr, NScriptMsg::EScriptLink link,
                                          const CValidConnectionPredicate* predicate) const;

  // The components of one kind that its links lead to, themselves or as part of an object.
  TUniqueId FindLinkedComponent(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                                EComponentInterfaceType type) const;
  TUniqueId FindLinkedComponent_if(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                                   EComponentInterfaceType type, const CValidConnectionPredicate& predicate) const;
  TUniqueId FindOneLinkedComponent(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                                   EComponentInterfaceType type) const;
  TUniqueId FindOneLinkedComponent_if(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                                      EComponentInterfaceType type,
                                      const CValidConnectionPredicate& predicate) const;
  void FindLinkedComponents(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                            EComponentInterfaceType type, rstl::vector< TUniqueId >& out) const;
  void FindLinkedComponents_if(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                               EComponentInterfaceType type, const CValidConnectionPredicate& predicate,
                               rstl::vector< TUniqueId >& out) const;
  void VisitLinkedComponents(CStateManager& mgr, NScriptMsg::EScriptLink link, EComponentInterfaceType type,
                             IGameObjectComponentVisitorNc& visitor) const;
  NGOCIter::CLinkedComponentRange LinkedComponentRange(const CStateManagerObject& objects,
                                                       NScriptMsg::EScriptLink link, EComponentInterfaceType type,
                                                       const CValidConnectionPredicate* predicate) const;
  NGOCIter::TRangeWrapper< NGOCIter::CLinkedComponentRange >
  LinkedComponentRangeWithData(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                               EComponentInterfaceType type, const CValidConnectionPredicate* predicate) const;

  // The first of several kinds that there is.
  TUniqueId FindLinkedComponentPrioritized_if(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                                              const rstl::vector< EComponentInterfaceType >& types,
                                              const CValidConnectionPredicate& predicate) const;
  void FindLinkedComponentsPrioritized(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                                       const rstl::vector< EComponentInterfaceType >& types,
                                       rstl::vector< TUniqueId >& out) const;
  NGOCIter::CLinkedComponentsPrioritizedRange
  LinkedComponentPrioritizedRange(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                                  const rstl::vector< EComponentInterfaceType >& types) const;
  NGOCIter::TRangeWrapper< NGOCIter::CLinkedComponentsPrioritizedRange >
  LinkedComponentPrioritizedRangeWithData(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                                          const rstl::vector< EComponentInterfaceType >& types) const;

  // The game inlines these; the names are guesses.
  inline const TUniqueId& GetUniqueId() const { return mUniqueId; }
  inline CEntityGOC* EntityGOC() const { return mEntity; }
  inline bool IsReallyActive() const { return (mActiveBits & 0x78) == 0x78; }
  inline bool IsReallyActiveButForLayer() const { return (mActiveBits & 0x58) == 0x58; }
  inline const SConnectionList& GetConnections() const { return mInstance->mConnections; }
  inline const SScriptLinkList& GetLinks() const { return mInstance->mLinks; }
  inline const SGOComponentInstanceData& GetInstanceData() const { return *mInstance; }
  inline const SGOComponentProperties& GetProperties() const { return *mProperties; }
  inline ELoadState GetLoadState() const { return ELoadState(mActiveBits & 7); }
  // Neither still being made nor deleted.
  inline bool IsThere() const { return (mActiveBits & 6) == kLS_EntityLoaded; }

  // One bit each in mActiveBits, above the load state: it only does something with all of them.
  inline bool IsComponentActive() const { return (mActiveBits & 8) != 0; }
  inline void SetLoadState(ELoadState state) { mActiveBits = uchar((mActiveBits & ~7) | state); }
  inline void SetComponentActive(bool active) { SetBit(8, active); }
  inline void SetGameObjectActive(bool active) { SetBit(0x10, active); }
  inline bool IsLayerActive() const { return (mActiveBits & 0x20) != 0; }
  inline void SetLayerActive(bool active) { SetBit(0x20, active); }
  inline void SetTemplateActive(bool active) { SetBit(0x40, active); }

protected:
  // What the level's file says about it, in the structure for its kind.
  template < typename T >
  inline const T& Properties() const {
    return *static_cast< const T* >(mProperties.get());
  }

  rstl::auto_ptr< SGOComponentInstanceData > mInstance;
  TUniqueId mUniqueId;
  CEntityGOC* mEntity;
  uchar mActiveBits;
  rstl::auto_ptr< const SGOComponentProperties > mProperties;

private:
  inline void SetBit(uchar bit, bool on) { mActiveBits = uchar(on ? mActiveBits | bit : mActiveBits & ~bit); }
};
CHECK_SIZEOF(CGameObjectComponent, 0x40);
