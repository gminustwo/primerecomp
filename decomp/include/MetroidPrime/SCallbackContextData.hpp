#pragma once

class CGameRenderCommandState;
class CStateManager;

// What CGameRenderBucketsMP1 hands to its callback.
struct SCallbackContextData {
  SCallbackContextData(const CStateManager& mgr, CGameRenderCommandState* state, void* context);

  const CStateManager* mStateManager;
  CGameRenderCommandState* mState;
  void* mContext;
};
