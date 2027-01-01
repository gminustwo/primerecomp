#pragma once

#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CGuiRenderCommand.hpp"
#include "types.h"

// What the node of a model that isn't in the world can be asked to do. The names of ids and fields are guesses.
namespace NCustomRender {

enum EGuiModelCommand { kGMC_Render, kGMC_RenderRetroView, kGMC_RenderProjection };

class CGuiModelCommand : public CGuiRenderCommand {
public:
  CGuiModelCommand(const rstl::rc_ptr< ISceneNodeHandle >& node, const CTransform4f& xf, const CModelFlagsMPT& flags);

  CTransform4f mTransform;
  CModelFlagsMPT mFlags;
};
CHECK_SIZEOF(CGuiModelCommand, 0x70);

class CGuiModelRetroViewCommand : public CGuiRenderCommand {
public:
  CGuiModelRetroViewCommand(const rstl::rc_ptr< ISceneNodeHandle >& node, const CTransform4f& view,
                            const CTransform4f& xf, const CModelFlagsMPT& flags);

  CTransform4f mView;
  CTransform4f mTransform;
  CModelFlagsMPT mFlags;
};
CHECK_SIZEOF(CGuiModelRetroViewCommand, 0xa0);

class CGuiModelProjectionCommand : public CGuiRenderCommand {
public:
  CGuiModelProjectionCommand(const rstl::rc_ptr< ISceneNodeHandle >& node, const CMatrix4f& viewProjection,
                             const CTransform4f& xf, const CModelFlagsMPT& flags);

  CMatrix4f mViewProjection;
  CTransform4f mTransform;
  CModelFlagsMPT mFlags;
};
CHECK_SIZEOF(CGuiModelProjectionCommand, 0xb0);

} // namespace NCustomRender
