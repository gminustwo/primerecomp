#pragma once

#include "types.h"

class CQuaternion;
class CStringHashedCase;
class CVector3f;

// What the elements of an effect can ask of the character that has it. Each answers false if it
// doesn't have what is asked for, and an id is -1 then.
class IParticleChar {
public:
  virtual ~IParticleChar() {}
  // mirrored: the one on the other side of the body
  virtual int GetBoneId(const CStringHashedCase& name, bool mirrored) const = 0;
  virtual int GetBoolId(const CStringHashedCase& name) const = 0;
  virtual bool GetBool(bool* out, int id) const = 0;
  virtual bool GetBoneLocation(CVector3f* out, int id) const = 0;
  virtual bool GetBoneRotation(CQuaternion* out, int id) const = 0;
};
