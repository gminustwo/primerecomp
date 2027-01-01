#pragma once

#include "GuiSys/CGuiWidget.hpp"
#include "GuiSys/CGuiWidgetCameraParams.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGuiCamera;
class CGuiFrameSceneNodeProxy;
class CGuiHeadWidget;
class CGuiLight;
class CGuiRenderCommandState;
class CInputStream;
class CSceneProxy;
class CToken;
class IFactory;
class IObjectStore;
enum EColorAssistMode : int;

// Widgets that are drawn together, from a file.
class CGuiFrame {
public:
  enum ERenderGroupFlag { kRGF_Normal, kRGF_Batched }; // the names are guesses

  CGuiFrame(CInputStream& in);
  ~CGuiFrame();

  static uint CurrentVersion();

  int LoadWidgetsInGame(CInputStream& in);
  void Initialize();
  void SortDrawOrder();
  void Update(float dt);
  void ProcessControllerInput(const NGuiUtils::SWidgetInput& input);
  void Touch(IObjectStore& store, const IFactory& factory, const CObjectId& id,
             const rstl::ncrc_ptr< CSceneProxy >& scene,
             const rstl::ncrc_ptr< rstl::vector< CObjectId > >& ids);
  // Whether there was none yet.
  bool BuildSceneNodeProxyIfNeeded(IObjectStore& store, const CObjectId& id,
                                   const rstl::ncrc_ptr< CSceneProxy >& scene);
  void ReleaseSceneNodeProxies();

  void Draw(CGuiRenderCommandState& state, float nearDepth, float farDepth,
            const CGuiWidgetDrawParms& parms) const;
  void DrawGroup(CGuiWidget::EGuiRenderGroup group, CGuiRenderCommandState& state,
                 ERenderGroupFlag flag, const CGuiWidgetDrawParms& parms) const;
  void DrawHelmet(CGuiWidgetCameraParams camera, CGuiRenderCommandState& state,
                  const CGuiWidgetDrawParms& parms) const;
  void DrawFaceReflection(CGuiRenderCommandState& state) const;
  void DrawVisorOverlay(CGuiRenderCommandState& state, const CToken& texture,
                        const CColor4f& color) const;

  void AddLight(CGuiLight* light);
  void RemoveLight(CGuiLight* light);
  void EnableLights(uint mask) const;
  void DisableLights() const;
  CGuiLight* GetFrameLight(uint index);

  CGuiWidget* FindWidget(const char* name) const;
  CGuiWidget* FindWidget(const rstl::string& name) const;
  CGuiWidget* FindWidget(int id) const;
  void SetHeadWidget(CGuiHeadWidget* widget);
  void SetFrameCamera(CGuiCamera* camera);
  void SetColorAssistModeForTextPanes(EColorAssistMode mode);

  inline CGuiCamera* GetFrameCamera() const { return mCamera; }
  inline CGuiFrameSceneNodeProxy* GetSceneNodeProxy() const { return mSceneNodeProxy.get(); }

private:
  static const uint skMaxLights = 2; // more than there is room for

  CObjectId mModel; // the one its widgets show the meshes of
  rstl::ncrc_ptr< CGuiFrameSceneNodeProxy > mSceneNodeProxy;
  CGuiHeadWidget* mHeadWidget;
  CGuiWidget* mRootWidget;
  CGuiCamera* mCamera;
  rstl::vector< CGuiWidget* > mWidgets;
  rstl::reserved_vector< rstl::vector< CGuiWidget* >, CGuiWidget::kRG_Count > mGroups;
  rstl::vector< CGuiLight* > mLights;
};
CHECK_SIZEOF(CGuiFrame, 0x100);

const CFactoryFnReturn FGuiFrameFactory(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data,
                                        int size, IObjectStore* store);

extern const SFactoryDefinition FGuiFrameFactoryDef;
