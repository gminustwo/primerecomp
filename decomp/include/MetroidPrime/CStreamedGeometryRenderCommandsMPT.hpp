#pragma once

#include "Kyoto/CObjectTag.hpp"
#include "MetroidPrime/CGameRenderCommand.hpp"
#include "types.h"

// What the node of geometry that is made each frame can be asked to do. The names of the ids and fields are guesses.
namespace NCustomRender {

enum EStreamedGeometryCommandMPT { kSGC_Priority, kSGC_BlurFrame, kSGC_FrameCapture, kSGC_Interference, kSGC_PlayerDeath };

// Draws one of the node's draw requests.
class CStreamedGeometryPriorityRenderCommandMPT : public CGameRenderCommand {
public:
  CStreamedGeometryPriorityRenderCommandMPT(const rstl::rc_ptr< ISceneNodeHandle >& node, int priority, uint request,
                                            bool frameBufferTexture, bool damageTint);
  bool GetCastsTo(const CFourCC& id) const override;
  static CFourCC GetInterfaceId();

  bool mUseFrameBufferTexture;
  bool mUseDamageTint;
  bool x26_;
  uint mRequest;
};
CHECK_SIZEOF(CStreamedGeometryPriorityRenderCommandMPT, 0x30);

class CStreamedGeometryFrameCaptureRenderCommandMPT : public CGameRenderCommand {
public:
  enum ECaptureCommandType { kCCT_Capture, kCCT_Release };

  CStreamedGeometryFrameCaptureRenderCommandMPT(const rstl::rc_ptr< ISceneNodeHandle >& node, int priority,
                                                ECaptureCommandType type);

  ECaptureCommandType mType;
};
CHECK_SIZEOF(CStreamedGeometryFrameCaptureRenderCommandMPT, 0x28);

class CStreamedGeometryBlurFrameRenderCommandMPT : public CGameRenderCommand {
public:
  CStreamedGeometryBlurFrameRenderCommandMPT(const rstl::rc_ptr< ISceneNodeHandle >& node, int priority, float amount);

  float mAmount;
};
CHECK_SIZEOF(CStreamedGeometryBlurFrameRenderCommandMPT, 0x28);

class CStreamedGeometryInterferenceRenderCommandMPT : public CGameRenderCommand {
public:
  enum ERenderMode { kRM_FullScreen, kRM_PauseScreen };

  CStreamedGeometryInterferenceRenderCommandMPT(const rstl::rc_ptr< ISceneNodeHandle >& node, int priority,
                                                float strength, float random, float time, ERenderMode mode,
                                                const CObjectTag& barTexture, const CObjectTag& cloudTexture);

  float mStrength;
  float mNormalizedRandom;
  float mTime;
  ERenderMode mMode;
  CObjectTag mBarTexture;
  CObjectTag mCloudTexture;
};
CHECK_SIZEOF(CStreamedGeometryInterferenceRenderCommandMPT, 0x98);

class CStreamedGeometryPlayerDeathRenderCommandMPT : public CGameRenderCommand {
public:
  CStreamedGeometryPlayerDeathRenderCommandMPT(const rstl::rc_ptr< ISceneNodeHandle >& node, int priority,
                                               float strength);

  float mStrength;
};
CHECK_SIZEOF(CStreamedGeometryPlayerDeathRenderCommandMPT, 0x28);

} // namespace NCustomRender
