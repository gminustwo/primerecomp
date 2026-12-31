#pragma once

class CPhysicsObject;

class IPhysicsWorldVisitorConst {
public:
  virtual ~IPhysicsWorldVisitorConst() = 0;
  virtual void Visit(const CPhysicsObject& object) = 0; // name is a guess
};
inline IPhysicsWorldVisitorConst::~IPhysicsWorldVisitorConst() {}
