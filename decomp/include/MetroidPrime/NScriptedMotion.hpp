#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CGameObjectComponent;
class CRandom16;
struct SLdrScriptedMotionCoordinateSpaceBundle;

// Motions a level's script starts: tracks, each with controls that move, turn or scale an object along splines.
namespace NScriptedMotion {
enum EDirection { kD_None = -1, kD_Forward, kD_Reverse }; // names of the values are guesses
enum EDriveType { kDT_Self, kDT_Parent };                 // names of the values are guesses

// Who moves it on.
struct SDriveTypeBundle {
  inline SDriveTypeBundle(EDriveType type, bool decayed) : mType(type), mDecayed(decayed) {}
  static SDriveTypeBundle CreateFromDriveType(EDriveType type);

  EDriveType mType;
  bool mDecayed; // from the parent's parent; the names are guesses
};
CHECK_SIZEOF(SDriveTypeBundle, 8);

// Names are guesses.
struct STimingData {
  inline STimingData() : mTime(0.f), mForward(true), mPingPong(false), mLoop(false) {}

  float mTime;
  bool mForward;
  bool mPingPong;
  bool mLoop;
};
CHECK_SIZEOF(STimingData, 8);

struct SActionResult {
  SActionResult operator&&(const SActionResult& other) const;
  SActionResult operator||(const SActionResult& other) const;

  bool x0_;
  bool x1_;
};
CHECK_SIZEOF(SActionResult, 2);

// The object while the controls change it.
class CMovedObject {
public:
  CMovedObject(const TUniqueId& id, const CTransform4f& xf);
  ~CMovedObject();

  CTransform4f GetCurrentTransform() const;
  void SetCurrentTransform(const CTransform4f& xf);
  void ApplyTranslation(const CVector3f& translation);
  void ApplyRotation(const CQuaternion& rotation);
  void ApplyScale(const CVector3f& scale);

  inline const CQuaternion& GetRotation() const { return mRotation; }
  // The scripted motion component inlines these; the names are guesses.
  inline const TUniqueId& GetId() const { return mId; }
  inline const CTransform4f& GetInitialTransform() const { return mInitialTransform; }
  inline const CVector3f& GetScale() const { return mScale; }
  inline CTransform4f GetUnscaledTransform() const { return mRotation.BuildTransform4f(mTranslation); }

private:
  CTransform4f mInitialTransform;
  CVector3f mTranslation;
  CQuaternion mRotation;
  CVector3f mScale;
  TUniqueId mId;
};
CHECK_SIZEOF(CMovedObject, 0x5c);

// What the tracks and controls tell the outside. The names of its functions are guesses.
class IContext {
public:
  virtual ~IContext();
  virtual CGameObjectComponent* GetComponent() = 0;
  virtual CRandom16& GetRandom() = 0;
  virtual CTransform4f EvaluateTargetTransform(const SLdrScriptedMotionCoordinateSpaceBundle& space) = 0;
  virtual void TrackStarted(const CDataEnumValue& track) = 0;
  virtual void TrackStopped(const CDataEnumValue& track) = 0;
  virtual void ControlStarted(const CDataEnumValue& control) = 0;
  virtual void ControlStopped(const CDataEnumValue& control) = 0;
  virtual void TrackMovesForward(const CDataEnumValue& track) = 0;
  virtual void TrackMovesInReverse(const CDataEnumValue& track) = 0;
  virtual void TrackMovesBothWays(const CDataEnumValue& track) = 0;
  virtual void ControlMovesForward(const CDataEnumValue& control) = 0;
  virtual void ControlMovesInReverse(const CDataEnumValue& control) = 0;
  virtual void TrackChangedDirection(const CDataEnumValue& track) = 0;
  virtual void ControlChangedDirection(const CDataEnumValue& control) = 0;
  virtual void TrackMoved(const CDataEnumValue& track, float from, float to, float duration,
                          const rstl::optional_object< EDirection >& direction) = 0;
  virtual void TrackSetToTime(const CDataEnumValue& track, float time) = 0;
  virtual void ControlMoved(const CDataEnumValue& control, float from, float to, float duration,
                            EDirection direction) = 0;
  virtual void ControlSetToTime(const CDataEnumValue& control, float time) = 0;
};

// One that both set stays what it was only when they agree.
void CombineDirections(rstl::optional_object< EDirection >& to, EDirection other);
void CombineDirections(rstl::optional_object< EDirection >& to, const rstl::optional_object< EDirection >& other);
const SDriveTypeBundle& DecayDriveTypeBundle(const SDriveTypeBundle& drive);
CTransform4f evaluate_coordinate_space(IContext& context, const SLdrScriptedMotionCoordinateSpaceBundle& space,
                                       const CMovedObject& object);
} // namespace NScriptedMotion
