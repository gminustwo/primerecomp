#pragma once

class CRenderSceneNodeProxy;
class CStateManager;

// Is shown the nodes that a component is drawn with. No class of the game is one, so the names of the functions are
// guesses.
class IRenderMethodNodeVisitor {
public:
  virtual ~IRenderMethodNodeVisitor();
  virtual void Visit(const CStateManager& mgr, const CRenderSceneNodeProxy& node) const = 0;
};

class IRenderMethodNodeVisitorNc {
public:
  virtual ~IRenderMethodNodeVisitorNc() {}
  virtual void Visit(CStateManager& mgr, CRenderSceneNodeProxy& node) = 0;
};
