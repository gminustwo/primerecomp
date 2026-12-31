#pragma once

#include "GuiSys/CGuiSpriteListSceneNodeProxy.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CSceneNodeProxy.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsTextureToken;
class CGuiCamera;
class CGuiFrame;
class CGuiWidget;
class CObjectId;
class CSceneProxy;
class CStateManager;
class IFactory;
class IObjectStore;

// The radar in the combat visor's corner.
class CHudRadarInterfaceMP1 {
public:
  // All of it is laid out as in the first game, only Y is up here and the dots are drawn in one go.
  struct SRadarPaintDrawParms {
    inline SRadarPaintDrawParms(const CVector3f& playerPos, const CTransform4f& preTranslate,
                                const CTransform4f& postTranslate, float scopeRadius, float scopeScalar, float alpha,
                                float xyRadius, float zRadius, float zCloseRadius)
    : mPlayerPos(playerPos)
    , mPreTranslate(preTranslate)
    , mPostTranslate(postTranslate)
    , mScopeRadius(scopeRadius)
    , mScopeScalar(scopeScalar)
    , mAlpha(alpha)
    , mXYRadius(xyRadius)
    , mZRadius(zRadius)
    , mZCloseRadius(zCloseRadius) {}

    CVector3f mPlayerPos;
    CTransform4f mPreTranslate;
    CTransform4f mPostTranslate;
    float mScopeRadius;
    float mScopeScalar;
    float mAlpha;
    float mXYRadius;
    float mZRadius;
    float mZCloseRadius;
  };

  CHudRadarInterfaceMP1(CGuiFrame& frame, const CStateManager& mgr);

  void SetIsVisibleGame(bool visible);
  void Update(float dt, const CStateManager& mgr, float alpha);
  void Touch(IObjectStore& store, const IFactory& factory, const CObjectId& id,
             const rstl::ncrc_ptr< CSceneProxy >& scene);
  void Draw(const CStateManager& mgr, float alpha) const;

private:
  void DrawRadarPaint(const CVector3f& enemyPos, float radius, float alpha, const SRadarPaintDrawParms& parms) const;

  TCachedToken< CGraphicsTextureToken > mRadarPaint;
  CTransform4f mRadarStuffXf;
  bool mVisibleGame : 1;
  bool mVisibleDebug : 1;
  CGuiWidget* mRadarStuff;
  CGuiCamera* mCamera;
  rstl::single_ptr< CGuiSpriteListSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mSprites; // the name is a guess
};
CHECK_SIZEOF(CHudRadarInterfaceMP1::SRadarPaintDrawParms, 0x84);
CHECK_SIZEOF(CHudRadarInterfaceMP1, 0x68);
