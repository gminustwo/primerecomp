#pragma once

#include "types.h"

class CAnimCollisionPrimInst;
class CChar;
class CEvalDataContext;
class CInputStream;
class COutputStream;
struct SAnimUvTransform;

// How a value is worked out: which function, and a number for it. The names of the fields are guesses.
class CEvalId {
public:
  typedef void (*TEvalFunc)(uint idx, CEvalDataContext* context, void* out);
  typedef void (*TTimeFunc)(uint idx, CEvalDataContext* context, double time);

  CEvalId(CInputStream& in);
  inline CEvalId() : mType(0), mIdx(0) {}
  void PutTo(COutputStream& out) const;

  static void GetValueIdxBit(uint idx, CEvalDataContext* context, uchar* out);
  static void GetValueIdxU32(uint idx, CEvalDataContext* context, uint* out);
  static void CalcAnimUV(uint idx, CEvalDataContext* context, SAnimUvTransform* out);
  static void GetIdentityTransform(uint idx, CEvalDataContext* context, SAnimUvTransform* out);
  static void CalcAnimUV_UTransOnly(uint idx, CEvalDataContext* context, SAnimUvTransform* out);
  static void CalcAnimUV_UTransOnly_1Float(uint idx, CEvalDataContext* context, float* out);

  static void UpdateSecondsToNative(uint idx, CEvalDataContext* context, double seconds);
  static void UpdateMultiple(uint idx, CEvalDataContext* context, double time);
  static void UpdateTimeContext(uint idx, CEvalDataContext* context, double time);
  static void SolveAnimReal(uint idx, CEvalDataContext* context);
  static void SetTimeContext(uint idx, CEvalDataContext* context, double time);
  static void SetTimePhase(uint idx, CEvalDataContext* context, double phase);
  static void SolveAnimNearest(uint idx, CEvalDataContext* context);

  static const TEvalFunc sEvalSet[5];
  static const TTimeFunc sTimeSet[7];

  uint mType : 5;
  uint mIdx : 27; // the node, for a character's shapes
};
CHECK_SIZEOF(CEvalId, 0x4);

// What moves a character's shapes along.
class CEvalCharId {
public:
  typedef void (*TPrimFunc)(uint node, CAnimCollisionPrimInst* inst, const CChar* chr);

  static void UpdateSphere(uint node, CAnimCollisionPrimInst* inst, const CChar* chr);
  static void UpdateAABox(uint node, CAnimCollisionPrimInst* inst, const CChar* chr);
  static void UpdateOBBox(uint node, CAnimCollisionPrimInst* inst, const CChar* chr);
  static void UpdateOOBoxTransform_Std(uint node, CAnimCollisionPrimInst* inst, const CChar* chr);
  static void UpdateCapsule(uint node, CAnimCollisionPrimInst* inst, const CChar* chr);
  static void UpdateCapsuleTransform_Std(uint node, CAnimCollisionPrimInst* inst, const CChar* chr);
  static void UpdateCylinder(uint node, CAnimCollisionPrimInst* inst, const CChar* chr);
  static void UpdateCylinderTransform_Std(uint node, CAnimCollisionPrimInst* inst, const CChar* chr);

  static const TPrimFunc sPrimSet[8];
};
