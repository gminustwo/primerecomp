#include "MetroidPrime/CStreamedGeometryRenderCommandsMPT.hpp"

#include "Kyoto/CFourCC.hpp"

namespace NCustomRender {

CStreamedGeometryPriorityRenderCommandMPT::CStreamedGeometryPriorityRenderCommandMPT(
    const rstl::rc_ptr< ISceneNodeHandle >& node, int priority, uint request, bool frameBufferTexture, bool damageTint)
: CGameRenderCommand(kSGC_Priority, node, priority)
, mUseFrameBufferTexture(frameBufferTexture)
, mUseDamageTint(damageTint)
, x26_(false)
, mRequest(request) {}

CFourCC CStreamedGeometryPriorityRenderCommandMPT::GetInterfaceId() { return CFourCC('S', 'G', 'E', 'O'); }

bool CStreamedGeometryPriorityRenderCommandMPT::GetCastsTo(const CFourCC& id) const {
  if (id == GetInterfaceId()) {
    return true;
  }
  return CGameRenderCommand::GetCastsTo(id);
}

CStreamedGeometryFrameCaptureRenderCommandMPT::CStreamedGeometryFrameCaptureRenderCommandMPT(
    const rstl::rc_ptr< ISceneNodeHandle >& node, int priority, ECaptureCommandType type)
: CGameRenderCommand(kSGC_FrameCapture, node, priority), mType(type) {}

CStreamedGeometryBlurFrameRenderCommandMPT::CStreamedGeometryBlurFrameRenderCommandMPT(
    const rstl::rc_ptr< ISceneNodeHandle >& node, int priority, float amount)
: CGameRenderCommand(kSGC_BlurFrame, node, priority), mAmount(amount) {}

CStreamedGeometryInterferenceRenderCommandMPT::CStreamedGeometryInterferenceRenderCommandMPT(
    const rstl::rc_ptr< ISceneNodeHandle >& node, int priority, float strength, float random, float time,
    ERenderMode mode, const CObjectTag& barTexture, const CObjectTag& cloudTexture)
: CGameRenderCommand(kSGC_Interference, node, priority)
, mStrength(strength)
, mNormalizedRandom(random)
, mTime(time)
, mMode(mode)
, mBarTexture(barTexture)
, mCloudTexture(cloudTexture) {}

CStreamedGeometryPlayerDeathRenderCommandMPT::CStreamedGeometryPlayerDeathRenderCommandMPT(
    const rstl::rc_ptr< ISceneNodeHandle >& node, int priority, float strength)
: CGameRenderCommand(kSGC_PlayerDeath, node, priority), mStrength(strength) {}

} // namespace NCustomRender
