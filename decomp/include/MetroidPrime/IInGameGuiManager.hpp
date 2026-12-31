#pragma once

class CStateManager;

// What draws a game's display, map and pause screen.
class IInGameGuiManager {
public:
  virtual ~IInGameGuiManager() {}
  virtual bool CheckBaseLoadComplete() const = 0;
  virtual bool CheckLoadComplete(CStateManager& mgr) = 0;
};
