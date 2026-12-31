#pragma once

#include "types.h"

class CStateManager;
class IRenderMethod;

class IRenderMethodVisitor {
public:
  virtual ~IRenderMethodVisitor();
  virtual void Visit(const CStateManager& mgr, const IRenderMethod& method) = 0;
};

class IRenderMethodVisitorNc {
public:
  virtual ~IRenderMethodVisitorNc() {}
  virtual void Visit(CStateManager& mgr, IRenderMethod& method) = 0;
};
