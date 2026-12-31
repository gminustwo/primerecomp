#define MPR_GUID_TEXT
#include "rstl/string.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Particles/CUVElement.hpp"
#include "Kyoto/Particles/NParticleDataFactoryUtils.hpp"

using namespace NParticleDataFactoryUtils;

namespace {

template < typename F >
inline IElement* CreateWithTexture(CBuildContext& ctx, const CObjectId& id, F create) {
  if (id == gkInvalidAssetId) {
    return nullptr;
  }
  const rstl::optional_object< CToken > texture =
      ctx.GetToken(CObjectTag('TXTR', id, ctx.mTag.GetRequester(), nullptr));
  return texture.valid() ? create(*texture) : nullptr;
}

// The texts are put together, but nothing shows them in this build.
inline rstl::string Join(const rstl::string& a, const rstl::string& b) {
  rstl::string result(a);
  result += b;
  return result;
}

inline void ReportInvalidTexture(CElementTypeReal& input, const char* text, const CObjectId& id) {
  input.reset(nullptr);
  Join(rstl::string_l(text), id.AsString());
}

inline IElement* CheckAnimationTime(IElement* element, const CElementTypeReal& time,
                                    const char* text) {
  if (!time->IsInitialOnly(element)) {
    return element;
  }
  delete element;
  rstl::string_l(text);
  return nullptr;
}

} // namespace

CElementTypeTexture CParticleDataFactory::GetTextureElement(CBuildContext& ctx, CInputStream& in,
                                                            bool& hasTransform) {
  hasTransform = false;
  IElement* element = nullptr;
  switch (in.ReadUint32()) {
  case 'CNST': {
    hasTransform = true;
    const CObjectId id(in);
    element = CreateWithTexture(ctx, id, [](const CToken& texture) -> IElement* {
      return new ("NA", nullptr) CUVEConstant(texture);
    });
    break;
  }
  case 'ATEX': {
    const CObjectId id(in);
    const int sizeX = GetIntElementAsConst(rstl::string_l("AnimTexture(SizeX)"), ctx, in, 0);
    const int sizeY = GetIntElementAsConst(rstl::string_l("AnimTexture(SizeY)"), ctx, in, 0);
    const int separationX =
        GetIntElementAsConst(rstl::string_l("AnimTexture(SeparationX)"), ctx, in, 0);
    const int separationY =
        GetIntElementAsConst(rstl::string_l("AnimTexture(SeparationY)"), ctx, in, 0);
    CElementTypeReal cycleFrames = GetIntAsReal(ctx, in, 1.0f);
    const bool loop = GetBool(in);
    element = CreateWithTexture(ctx, id, [&](const CToken& texture) -> IElement* {
      return new ("NA", nullptr)
          CUVEAnimTexture(texture, sizeX, sizeY, separationX, separationY, cycleFrames, loop);
    });
    if (element == nullptr) {
      ReportInvalidTexture(cycleFrames,
                           "Invalid texture for 'Texture Palette: Animation Time (DEPRECATED)' "
                           "evaluator (ATEX): ",
                           id);
    }
    break;
  }
  case 'ATFB': {
    hasTransform = true;
    const CObjectId id(in);
    CElementTypeReal cycleFrames = GetIntAsReal(ctx, in, 1.0f);
    const bool loop = GetBool(in);
    element = CreateWithTexture(ctx, id, [&](const CToken& texture) -> IElement* {
      return new ("NA", nullptr) CUVEAnimFlipBookTexture(texture, cycleFrames, loop);
    });
    if (element != nullptr) {
      element = CheckAnimationTime(
          element, cycleFrames,
          "Illegal Animation Time evaluator for 'Texture Array: Animation Time' evaluator (ATFB). "
          "Initial only evaluators are not supported.");
    } else {
      ReportInvalidTexture(
          cycleFrames,
          "Invalid texture for 'Texture Array: Animation Time' evaluator (ATFB): ", id);
    }
    break;
  }
  case 'ATX2': {
    const CObjectId id(in);
    const int columns =
        GetIntElementAsConst(rstl::string_l("TexturePalette:AnimationTime(NumCellsX)"), ctx, in, 1);
    const int rows =
        GetIntElementAsConst(rstl::string_l("TexturePalette:AnimationTime(NumCellsY)"), ctx, in, 1);
    CElementTypeReal cycleFrames = GetIntAsReal(ctx, in, 1.0f);
    const bool loop = GetBool(in);
    element = CreateWithTexture(ctx, id, [&](const CToken& texture) -> IElement* {
      return new ("NA", nullptr) CUVEAnimTexture(texture, columns, rows, cycleFrames, loop);
    });
    if (element != nullptr) {
      element = CheckAnimationTime(element, cycleFrames,
                                   "Illegal Animation Time evaluator for 'Texture Palette: "
                                   "Animation Time' evaluator (ATX2). Initial only evaluators are "
                                   "not supported.");
    } else {
      ReportInvalidTexture(
          cycleFrames,
          "Invalid texture for 'Texture Palette: Animation Time' evaluator (ATX2): ", id);
    }
    break;
  }
  case 'TEXP': {
    const CObjectId id(in);
    const int sizeX = GetIntElementAsConst(rstl::string_l("TexturePalette(SizeX)"), ctx, in, 0);
    const int sizeY = GetIntElementAsConst(rstl::string_l("TexturePalette(SizeY)"), ctx, in, 0);
    CElementTypeReal percent = GetRealElement(ctx, in);
    element = CreateWithTexture(ctx, id, [&](const CToken& texture) -> IElement* {
      return new ("NA", nullptr) CUVETexturePalette(texture, sizeX, sizeY, percent);
    });
    if (element == nullptr) {
      ReportInvalidTexture(percent,
                           "Invalid texture for 'Texture Palette: Frame Selection (DEPRECATED)' "
                           "evaluator (TEXP): ",
                           id);
    }
    break;
  }
  case 'TXFB': {
    hasTransform = true;
    const CObjectId id(in);
    CElementTypeReal percent = GetRealElement(ctx, in);
    element = CreateWithTexture(ctx, id, [&](const CToken& texture) -> IElement* {
      return new ("NA", nullptr) CUVETextureFlipBook(texture, percent);
    });
    if (element == nullptr) {
      ReportInvalidTexture(
          percent, "Invalid texture for 'Texture Array: Frame Selection' evaluator (TXFB): ", id);
    }
    break;
  }
  case 'TXP2': {
    const CObjectId id(in);
    const int columns = GetIntElementAsConst(
        rstl::string_l("TexturePalette:FrameSelection(NumCellsX)"), ctx, in, 1);
    const int rows = GetIntElementAsConst(
        rstl::string_l("TexturePalette:FrameSelection(NumCellsY)"), ctx, in, 1);
    CElementTypeReal percent = GetRealElement(ctx, in);
    element = CreateWithTexture(ctx, id, [&](const CToken& texture) -> IElement* {
      return new ("NA", nullptr) CUVETexturePalette(texture, percent, columns, rows);
    });
    if (element == nullptr) {
      ReportInvalidTexture(
          percent, "Invalid texture for 'Texture Palette: Frame Selection' evaluator (TXP2): ", id);
    }
    break;
  }
  default:
    break;
  }
  return CElementTypeTexture(element);
}
