#pragma once

#include "Kyoto/Graphics/CTextSceneNodeProxy.hpp"
#include "Kyoto/Text/NRenderText.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CObjectId;
class CSceneProxy;
class CTransform4f;
class CVector2f;
class CVector3f;
class IObjectStore;

// A text in a scene of its own choice.
class CTextPane {
public:
  CTextPane(const rstl::u16string& text, const CObjectId& font, const CObjectId& requester, float x28,
            const CVector2f& extents, const NRenderText::SFontColors& colors, int outlineSize,
            const CVector3f& shadowOffset, float fadeTime, float charsPerSecond,
            const NRenderText::TTextOptions& options, const CTransform4f& xf, IObjectStore& store,
            const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::ncrc_ptr< rstl::vector< CObjectId > >& images);

  // Null without a text or a font.
  static CTextSceneNodeProxy*
  BuildSceneNodeProxy(const rstl::u16string& text, const CObjectId& font, const CObjectId& requester, float x28,
                      const CVector2f& extents, const NRenderText::SFontColors& colors, int outlineSize,
                      const CVector3f& shadowOffset, float fadeTime, float charsPerSecond,
                      const NRenderText::TTextOptions& options, const CTransform4f& xf, IObjectStore& store,
                      const rstl::ncrc_ptr< CSceneProxy >& scene,
                      const rstl::ncrc_ptr< rstl::vector< CObjectId > >& images);

  bool GetActive() const;
  void SetActive(bool active);
  rstl::ncrc_ptr< CTextSceneNodeProxy >& SceneNodePtr();

private:
  rstl::ncrc_ptr< CTextSceneNodeProxy > mNode; // the name is a guess
};
CHECK_SIZEOF(CTextPane, 0x10);
