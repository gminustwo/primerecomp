#include "Kyoto/Text/CTextPane.hpp"

#include "Kyoto/Basics/COsContext.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "Kyoto/Graphics/ISceneNodeBuilder.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Text/CFont.hpp"
#include "Kyoto/Text/NMessageTableManager.hpp"

CTextPane::CTextPane(const rstl::u16string& text, const CObjectId& font, const CObjectId& requester, float x28,
                     const CVector2f& extents, const NRenderText::SFontColors& colors, int outlineSize,
                     const CVector3f& shadowOffset, float fadeTime, float charsPerSecond,
                     const NRenderText::TTextOptions& options, const CTransform4f& xf, IObjectStore& store,
                     const rstl::ncrc_ptr< CSceneProxy >& scene,
                     const rstl::ncrc_ptr< rstl::vector< CObjectId > >& images) {
  mNode = NSceneNodeProxy::make_scene_node_proxy_ptr(BuildSceneNodeProxy(text, font, requester, x28, extents, colors,
                                                                         outlineSize, shadowOffset, fadeTime,
                                                                         charsPerSecond, options, xf, store, scene,
                                                                         images));
}

CTextSceneNodeProxy*
CTextPane::BuildSceneNodeProxy(const rstl::u16string& text, const CObjectId& font, const CObjectId& requester,
                               float x28, const CVector2f& extents, const NRenderText::SFontColors& colors,
                               int outlineSize, const CVector3f& shadowOffset, float fadeTime, float charsPerSecond,
                               const NRenderText::TTextOptions& options, const CTransform4f& xf, IObjectStore& store,
                               const rstl::ncrc_ptr< CSceneProxy >& scene,
                               const rstl::ncrc_ptr< rstl::vector< CObjectId > >& images) {
  if (text.empty() || font == CObjectId::Invalid()) {
    return nullptr;
  }
  const NMessageTableManager::CTextElementInfo info(text, images);
  const CTextSceneNodeCreateData data(CRenderSceneNodeCreateData("TextPane"), store, info, x28, extents,
                                      CVector2f::skZeroVector, font, requester,
                                      CFont::GetAtlasFromLanguage(COsContext::GetLanguage()), colors, outlineSize,
                                      shadowOffset, fadeTime, charsPerSecond,
                                      rstl::vector< rstl::pair< float, int > >(), options);
  return CTextSceneNodeProxy::Build(scene, data, xf, true);
}

bool CTextPane::GetActive() const { return mNode.get() != nullptr && mNode->IsActive(); }

void CTextPane::SetActive(bool active) {
  if (mNode.get() != nullptr) {
    mNode->SetActive(active);
  }
}

rstl::ncrc_ptr< CTextSceneNodeProxy >& CTextPane::SceneNodePtr() { return mNode; }
