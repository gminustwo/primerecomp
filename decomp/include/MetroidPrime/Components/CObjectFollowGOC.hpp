#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NObjectFollow.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/TPrimitiveShapeList.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CPathControlGOC;
class CChar;
struct SLdrIPrimitiveShapeData;

// Keeps the objects linked to it where another one is: an object, a joint of its character, the camera or the listener.
class CObjectFollowGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CObjectFollowGOC);

  CObjectFollowGOC(SGOComponentInfo& info);
  ~CObjectFollowGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void PostAreaMoved(CStateManager& mgr, const CVector3f& offset) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_ReInitialize(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ForceUpdate(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_AddOriginatorAsDynamicFollower(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableDebugDraw(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RemoveOriginatorAsDynamicDriver(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RemoveOriginatorAsDynamicFollower(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisableDebugDraw(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetOriginatorAsDynamicDriver(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ClearDynamicFollowers(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ClearDynamicDriver(CStateManager& mgr, const CScriptMsg& msg);

  void AfterUpdateDisplayManagerObjectFollowCamera(CStateManager& mgr, float dt);
  void ObjectFollowJointCallback(CStateManager& mgr, float dt);
  void TransformChangedExternally(const CEntityGOC& entity);
  void SetDynamicDriverById(CStateManager& mgr, TUniqueId id);
  void ConnectAfterUpdateCallback(NObjectFollow::TMovedSignal::slot& slot);
  bool HasPotentialDrivenObjects() const;
  bool HasDrivenObjects(const CStateManager& mgr) const;
  ELdrObjectFollowType GetObjectFollowType() const;
  int GetJointSegId(const CStateManager& mgr, const rstl::string& name) const;
  CEntityGOC* OverrideDriverOrientationEntity(CStateManager& mgr) const;
  CEntityGOC* DriverEntity(CStateManager& mgr) const;
  void AddDynamicFollower(CStateManager& mgr, TUniqueId id);
  void RemoveDynamicFollower(CStateManager& mgr, TUniqueId id);
  void SetPrimitiveShapeList(const TPrimitiveShapeList& shapes);
  void SetUnwindingPhase(float phase);

private:
  class CMoverVisitor;
  class CSetDriverVisitor;
  enum EResolveProxyType : int { kRP_No, kRP_Yes }; // the names of the values are guesses
  typedef rstl::growable_reserved_vector< TUniqueId, 32 > TGeneratedIds;

  void ConnectFunctors(CStateManager& mgr);
  void DynamicDriverOrFollowerChange(CStateManager& mgr);
  void GatherVolumes(CStateManager& mgr);
  bool TryCacheInitialTransformFromInitialTransformDriverOverride(CStateManager& mgr);
  const CEntityGOC* GetDriverEntity(const CStateManager& mgr, const EResolveProxyType& resolve) const;
  TUniqueId GetDriverId(const CStateManager& mgr) const;
  const CEntityGOC* GetOverrideDriverOrientationEntity(const CStateManager& mgr) const;
  bool DoesDriverHaveDynamicPhysics(const CStateManager& mgr) const;
  CTransform4f GetJointBaseTransform(const CStateManager& mgr, int joint) const;
  CTransform4f GetJointTransform(CStateManager& mgr, int joint) const;
  CTransform4f GetTransformFromMovementDirection(const CTransform4f& xf) const;
  void ObjectFollowObjectCallback(CStateManager& mgr, float dt);
  void AfterUpdateDisplayManagerObjectFollowAudioListener(CStateManager& mgr, float dt);
  void ObjectFollowJointCallbackAdapter(CStateManager& mgr, float dt, NObjectFollow::EMovedObject moved);
  void ObjectFollowObjectCallbackAdapter(CStateManager& mgr, float dt, NObjectFollow::EMovedObject moved);
  void AfterUpdateDisplayManagerObjectFollowCameraAdapter(CStateManager& mgr, float dt,
                                                          NObjectFollow::EMovedObject moved);
  void AfterUpdateDisplayManagerObjectFollowAudioListenerAdapter(CStateManager& mgr, float dt,
                                                                 NObjectFollow::EMovedObject moved);
  void AfterUpdateSignalNoOp(CStateManager& mgr, float dt, NObjectFollow::EMovedObject moved);
  void EntitiesGeneratedCallback(CStateManager& mgr, const TGeneratedIds& ids);
  void StopDrivingEntity(const TUniqueId& id);
  void DoFollowTransform(CStateManager& mgr, const CTransform4f& xf,
                         rstl::optional_object< rstl::vector< TUniqueId > > only);
  void MoveScriptObject(const CStateManager& mgr, CEntityGOC& entity, const CTransform4f& xf);
  void MovePathControlObject(CStateManager& mgr, CPathControlGOC& path, const CTransform4f& xf);
  CTransform4f UnwindPathAsTransformationOffset(const CStateManager& mgr, const CTransform4f& xf,
                                                const CTransform4f& base);
  const CPathControlGOC* GetTransformUnwindingPathControl(const CStateManager& mgr);

  // The game inlines these; the names are guesses.
  inline void CacheInitialTransform(const CTransform4f& base, const CTransform4f& xf);
  inline void ApplyOverrideOrientation(const CStateManager& mgr, CTransform4f& xf) const;
  inline void ApplyDriverOrientation(const CStateManager& mgr, CTransform4f& xf);
  inline void Follow(CStateManager& mgr, const CTransform4f& xf);
  inline void ConnectUpdate(CObjectFollowGOC* other, TFrameSignal& signal, TFrameSignal::slot& slot,
                            void (CObjectFollowGOC::*update)(CStateManager&, float),
                            void (CObjectFollowGOC::*adapter)(CStateManager&, float, NObjectFollow::EMovedObject));
  inline bool IsDynamicFollower(TUniqueId id) const;

  // The names of the fields are guesses.
  TFrameSignal::slot mObjectFollowJointCallbackSlot1; // after the physics
  TFrameSignal::slot mObjectFollowJointCallbackSlot2; // after everything thought
  TFrameSignal::slot mAfterUpdateDisplayManagerObjectFollowCameraSlot;
  TTransformSignal::slot mTransformChangedExternallySlot;
  rstl::single_ptr< ISlot > mEntitiesGeneratedSlot;
  int mJoint;
  CTransform4f mInitialBase; // the driver's place in the room, or the joint's in its bind pose
  CTransform4f mInitialBaseInverse;
  CTransform4f mInitial;
  CTransform4f mInitialInverse;
  CTransform4f mLast; // the one followed last
  CVector3f mLastDirection;
  bool mDriverMoved;
  bool mShapesGiven; // by others, not from its properties
  bool mDebugDraw;
  bool mFollowGenerated;
  rstl::vector< TUniqueId > mDynamicFollowers;
  TUniqueId mDynamicDriver;
  rstl::vector< TUniqueId > mVolumes;
  TPrimitiveShapeList mShapes;
  TFunctorR< void, CStateManager&, float > mUpdate;
  NObjectFollow::TMovedSignal mAfterUpdateSignal;
  NObjectFollow::TMovedSignal::slot mAfterUpdateSlot; // to the one it waits for
  rstl::vector< rstl::pair< TUniqueId, rstl::single_ptr< ISlot > > > mPickupSlots;
  float mUnwindingPhase;
};
CHECK_SIZEOF(CObjectFollowGOC, 0x480);
