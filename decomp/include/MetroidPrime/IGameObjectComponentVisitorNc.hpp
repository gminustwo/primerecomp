#pragma once

#include "types.h"

class CGameObjectComponent;
class CStateManager;

class IGameObjectComponentVisitorNc {
public:
  virtual ~IGameObjectComponentVisitorNc();
  virtual void Visit(CStateManager& mgr, CGameObjectComponent& component) = 0;
};
