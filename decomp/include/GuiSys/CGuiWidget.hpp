#pragma once

#include "GuiSys/CGuiObject.hpp"
#include "GuiSys/CGuiWidgetDrawParms.hpp"
#include "GuiSys/NGuiUtils.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CGuiFrame;
class CGuiRenderCommandState;
class CInputStream;
class CObjectId;
class COutputStream;
class CSceneProxy;
class IFactory;
class IObjectStore;

namespace rstl {
template < typename T >
class ncrc_ptr;
template < typename T, typename Alloc >
class vector;
} // namespace rstl

class CGuiWidget : public CGuiObject {
public:
  enum EGuiModelDrawFlags {
    kGMDF_Shadeless,
    kGMDF_Opaque,
    kGMDF_Alpha,
    kGMDF_Additive,
    kGMDF_AlphaAdditiveOverdraw,
  };
  // The languages a widget is there for. The values' names are guesses.
  enum ELanguageRequirement { kLR_None, kLR_European, kLR_Japanese, kLR_ChineseKorean };
  // How a widget is drawn. The values' names say what the frame does with them.
  enum EGuiRenderGroup {
    kRG_None, // by its own Draw
    kRG_Normal1,
    kRG_Normal2,
    kRG_Normal3,
    kRG_Batched1,
    kRG_Batched2,
    kRG_Batched3,
    kRG_SamusHelmet,
    kRG_FaceReflection,
    kRG_VisorOverlay,
    kRG_Count
  };
  // Also what a frame's file has. The values' names are guesses.
  enum EWidgetType {
    kWT_None = -1,
    kWT_Widget,
    kWT_Camera,
    kWT_EnergyBar,
    kWT_Group,
    kWT_HeadWidget,
    kWT_ImagePane,
    kWT_Light,
    kWT_MapWindow,
    kWT_Meter,
    kWT_Model,
    kWT_SliderGroup,
    kWT_TableGroup,
    kWT_TextPane
  };

  CGuiWidget();
  CGuiWidget(CInputStream& in, CGuiFrame* frame);

  static CGuiWidget* Create(CInputStream& in, CGuiFrame* frame);
  static void PutTo(COutputStream& out, int selfId, int parentId, int workerId, rstl::string name,
                    bool visible, bool active, bool cullFaces, CColor4f color,
                    EGuiModelDrawFlags drawFlags, ELanguageRequirement language, CTransform4f xf);

  ~CGuiWidget() override;
  void Update(float dt) override;
  virtual EWidgetType GetWidgetType() const;
  virtual void Initialize(const CGuiFrame* frame);
  virtual void Draw(const CGuiFrame& frame, CGuiRenderCommandState& state,
                    const CGuiWidgetDrawParms& parms) const;
  virtual void ProcessControllerInput(const NGuiUtils::SWidgetInput& input);
  virtual void Touch(IObjectStore& store, const IFactory& factory, const CObjectId& id,
                     const rstl::ncrc_ptr< CSceneProxy >& scene,
                     const rstl::ncrc_ptr< rstl::vector< CObjectId, rstl::rmemory_allocator > >& ids);
  virtual void ReleaseSceneNodeProxies();
  virtual bool GetIsVisible() const;
  virtual bool GetIsActive() const;
  virtual bool AddWorkerWidget(CGuiWidget* worker);
  virtual const rstl::reserved_vector< uint, 32 >& GetMeshIndexes() const;
  virtual EGuiRenderGroup GetRenderGroup() const;
  virtual void OnToggleActive();
  virtual void OnToggleVisible();

  void RecalcColorContribution();
  void AddChildWidget(CGuiWidget* widget, bool makeWorldLocal, bool atEnd);
  void InitializeRecursive(const CGuiFrame* frame);
  CGuiWidget* FindWidget(int id);
  CGuiWidget* FindWidget(const rstl::string& name);
  void SetColor(const CColor4f& color);
  void RecalcWidgetColor(NGuiUtils::ETraversalMode mode);
  void SetVisibility(bool visible, NGuiUtils::ETraversalMode mode);
  void SetIsVisible(bool visible);
  void SetIdlePosition(const CVector3f& pos, bool reapply);
  void ReapplyXform();
  CVector3f GetIdlePosition() const;
  CVector3f GetCurrentPosition() const;
  void Translate(const CVector3f& offset, bool reapply);
  void Scale(const CVector3f& scale, bool reapply);
  void SetIsActive(bool active);
  void SetIsEnabled(bool enabled);
  bool GetIsEnabled() const;
  bool ShouldDraw(bool transparent) const;

  inline CGuiWidget* ChildWidget() const { return static_cast< CGuiWidget* >(ChildObject()); }
  inline CGuiWidget* NextWidget() const { return static_cast< CGuiWidget* >(NextSibling()); }
  inline int GetWidgetID() const { return mSelfId; }
  inline int GetWorkerId() const { return mWorkerId; }
  inline const rstl::string& GetName() const { return mName; }
  inline const CColor4f& GetColor() const { return mColor; }
  inline const CColor4f& GetModifiedColor() const { return mColor2; }
  inline EGuiModelDrawFlags GetDrawFlags() const { return mDrawFlags; }
  inline void SetDrawFlags(EGuiModelDrawFlags flags) { mDrawFlags = flags; }
  inline const CTransform4f& GetIdleXform() const { return mIdleXf; }
  inline void SetIdleXform(const CTransform4f& xf, bool reapply = true) {
    mIdleXf = xf;
    if (reapply) {
      ReapplyXform();
    }
  }
  // With the parents' color and what the frame is drawn with.
  inline CColor4f GetDrawColor(const CGuiWidgetDrawParms& parms) const {
    const float alpha = parms.GetAlpha();
    return CColor4f(mColor2.GetRed(), mColor2.GetGreen(), mColor2.GetBlue(),
                    alpha * mColor2.GetAlpha());
  }
  inline bool GetIsForLanguage() const { return mForLanguage; }
  inline bool GetIsBackfaceCullingOn() const { return mCullFaces; }
  inline bool GetIsDepthBackwards() const { return mDepthGreater; }
  inline bool GetIsAlwaysDepthRead() const { return mDepthTest; }
  inline bool GetIsAlwaysDepthWrite() const { return mDepthWrite; }
  inline void SetIsAlwaysDepthWrite(bool write) { mDepthWrite = write; }
  inline void SetIsDepthBackwards(bool backwards) { mDepthGreater = backwards; }
  inline void SetIsAlwaysDepthRead(bool read) { mDepthTest = read; }

private:
  friend struct CGuiWidgetLayout;

  static bool IsForLanguage(ELanguageRequirement requirement);

  int mSelfId;
  int mParentId;
  int mWorkerId;
  rstl::string mName;
  bool mIsVisible : 1;
  bool mIsActive : 1;
  bool mCullFaces : 1;
  CColor4f mColor;
  EGuiModelDrawFlags mDrawFlags;
  ELanguageRequirement mLanguage;
  CTransform4f mIdleXf;
  CColor4f mColor2; // with the parents' color
  bool mIsEnabled : 1;
  bool mDepthGreater : 1;
  bool mDepthTest : 1;
  bool mDepthWrite : 1;
  bool mWritesDepth : 1;     // it isn't transparent, or writes it anyway
  bool mColorContributes : 1; // false when the color makes it invisible
  bool mForLanguage : 1;
};
CHECK_SIZEOF(CGuiWidget, 0x108);

struct CGuiWidgetLayout {
  CHECK_OFFSETOF(CGuiWidget, mSelfId, 0x84);
  CHECK_OFFSETOF(CGuiWidget, mName, 0x90);
  CHECK_OFFSETOF(CGuiWidget, mColor, 0xac);
  CHECK_OFFSETOF(CGuiWidget, mIdleXf, 0xc4);
  CHECK_OFFSETOF(CGuiWidget, mColor2, 0xf4);
};
