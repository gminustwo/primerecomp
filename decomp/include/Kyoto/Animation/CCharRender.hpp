#pragma once

#include "Kyoto/Animation/CAnimRenderBounds.hpp"
#include "Kyoto/Animation/CAnimRenderData.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharRenderProxyBuilder.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CCharConstruct;
class CSceneProxy;
class CSkinnedModelSceneNodeProxy;

// What the nodes of a character are made with. The names of the fields are guesses.
class CCharProxyExt {
public:
  CCharProxyExt(const CCharConstruct& construct);
  ~CCharProxyExt();
  void SetRenderProxyBuilder(const rstl::rc_ptr< ICharRenderProxyBuilder >& builder);

  rstl::rc_ptr< ICharRenderProxyBuilder > mBuilder;
  rstl::ncrc_ptr< CSceneProxy > mScene;
  int mStoreId;
};
CHECK_SIZEOF(CCharProxyExt, 0x28);

// The part of a CChar with its models. The names of the fields are guesses.
class CCharRender {
public:
  typedef rstl::ncrc_ptr< CSkinnedModelSceneNodeProxy > TProxy;

  static bool InitConstruct(CCharConstruct& construct);
  CCharRender(CCharConstruct& construct);
  ~CCharRender();

  bool InitCharacter(CChar& chr);
  void UpdateProxyActive(CChar& chr, bool active);
  bool PreRender(CChar& chr, NAnim::EShouldRender render); // whether anything is drawn
  void SetSelectedModelIdx(CChar& chr, int model);
  void EnableModelIdx(CChar& chr, int model);
  void SetRenderBounds(CAnimRenderBounds* bounds); // now owns it
  bool EnableAuxModel(CChar& chr, int model, bool enable); // shown besides the selected one
  TProxy& RenderProxy(int model);
  bool SetRenderProxy(int model, const TProxy& proxy);
  void ClearRenderProxy();
  void SetSceneGroupId(uchar id);

  inline int GetSelectedModelIdx() const { return mSelectedModel; } // -1: none
  inline void SetDepthBias(float bias) { mDepthBias = bias; }
  inline bool UpdatesParticles() const { return mUpdatesParticles; }
  inline void SetUpdatesParticles(bool updates) { mUpdatesParticles = updates; }
  inline bool IsShown(const CChar& chr) const { return chr.IsActive() && mVisible && mEnabled; }
  inline TProxy* Proxies() { return reinterpret_cast< TProxy* >(At(mModels)); }
  // The names of these three are guesses.
  inline const CAnimRenderDataRef& GetRenderData() const { return mRenderData; }
  inline void SetRenderData(const CAnimRenderDataRef& data) { mRenderData = data; }
  inline CAnimRenderBounds* RenderBounds() const { return mBounds.get(); }
  inline CCharProxyExt& Shared() { return *reinterpret_cast< CCharProxyExt* >(At(mShared)); }
  inline const rstl::ncrc_ptr< CSceneProxy >& GetScene() const {
    return reinterpret_cast< const CCharProxyExt* >(reinterpret_cast< const char* >(this) + mShared)->mScene;
  }

private:
  // Its parts follow it in memory.
  inline char* At(ushort offset) { return reinterpret_cast< char* >(this) + offset; }
  inline ushort* Programs() { return reinterpret_cast< ushort* >(At(mPrograms)); }
  inline uchar* Program(int model) { return reinterpret_cast< uchar* >(At(mProgram)) + Programs()[model]; }
  inline void SetProxyActive(int model, bool active);
  inline void Drop(int model); // forgets its node

  uchar mEnabled : 1;
  uchar mVisible : 1;
  uchar mUpdatesParticles : 1;
  signed char mSelectedModel;
  uchar mModelCount;
  ushort mModels;
  ushort mPrograms; // for each model where its operations begin
  ushort mShared;
  ushort mProgram; // the operations that tell its nodes what changed
  uint mActiveProxies; // a bit for each model
  uint mUsedProxies;
  uint mAuxModels;
  rstl::single_ptr< CAnimRenderBounds > mBounds;
  CAnimRenderDataRef mRenderData;
  float mDepthBias;
};
CHECK_SIZEOF(CCharRender, 0x30);
