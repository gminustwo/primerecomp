#include "GuiSys/CGuiModelRenderCommands.hpp"

namespace NCustomRender {

CGuiModelCommand::CGuiModelCommand(const rstl::rc_ptr< ISceneNodeHandle >& node, const CTransform4f& xf,
                                   const CModelFlagsMPT& flags)
: CGuiRenderCommand(kGMC_Render, node), mTransform(xf), mFlags(flags) {}

CGuiModelRetroViewCommand::CGuiModelRetroViewCommand(const rstl::rc_ptr< ISceneNodeHandle >& node,
                                                     const CTransform4f& view, const CTransform4f& xf,
                                                     const CModelFlagsMPT& flags)
: CGuiRenderCommand(kGMC_RenderRetroView, node), mView(view), mTransform(xf), mFlags(flags) {}

CGuiModelProjectionCommand::CGuiModelProjectionCommand(const rstl::rc_ptr< ISceneNodeHandle >& node,
                                                       const CMatrix4f& viewProjection, const CTransform4f& xf,
                                                       const CModelFlagsMPT& flags)
: CGuiRenderCommand(kGMC_RenderProjection, node), mViewProjection(viewProjection), mTransform(xf), mFlags(flags) {}

} // namespace NCustomRender
