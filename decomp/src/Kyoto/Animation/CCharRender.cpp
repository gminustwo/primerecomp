#include "Kyoto/Animation/CCharRender.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CAnimCollisionPrim.hpp"
#include "Kyoto/Animation/CAnimCollisionPrimData.hpp"
#include "Kyoto/Animation/CCharConstruct.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Animation/NAnimOp.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CStoreManager.hpp"
#include "Kyoto/Graphics/CRenderModel.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/new.hpp"

// What a model that isn't there gets.
static rstl::ncrc_ptr< CSkinnedModelSceneNodeProxy > sNoProxy;

// Takes the highest bit out of bits and says which it was.
static inline int TakeHighestBit(uint& bits) {
  const int bit = 31 - __builtin_clz(bits);
  bits &= ~(1u << bit);
  return bit;
}

CCharProxyExt::CCharProxyExt(const CCharConstruct& construct)
: mBuilder(construct.mBuilder), mScene(construct.mScene), mStoreId(construct.mStoreId) {}

CCharProxyExt::~CCharProxyExt() {}

void CCharProxyExt::SetRenderProxyBuilder(const rstl::rc_ptr< ICharRenderProxyBuilder >& builder) { mBuilder = builder; }

bool CCharRender::InitConstruct(CCharConstruct& construct) {
  const CCharInfo& info = ***construct.mInfo;
  const int programs = sizeof(CCharRender) + info.GetModelCount() * int(sizeof(TProxy) + sizeof(short));
  construct.mRenderSize = ((programs + info.GetRenderContext().mExtraSize + 7) & ~7) + sizeof(CCharProxyExt);
  return true;
}

CCharRender::CCharRender(CCharConstruct& construct)
: mEnabled(true), mVisible(true), mUpdatesParticles(true), mSelectedModel(-1), mModelCount(0), mModels(0), mPrograms(0),
  mShared(0), mProgram(0), mActiveProxies(0), mUsedProxies(0), mAuxModels(0), mDepthBias(0.f) {
  const CCharInfo& info = ***construct.mInfo;
  const CCharInfo::SRenderContext& context = info.GetRenderContext();
  mModelCount = info.GetModelCount();
  mModels = sizeof(CCharRender);
  const int programs = mModels + mModelCount * int(sizeof(TProxy));
  const int program = programs + mModelCount * int(sizeof(short));
  mPrograms = programs;
  mProgram = program;
  mShared = (program + context.mExtraSize + 7) & ~7;
  ::new (static_cast< void* >(&Shared())) CCharProxyExt(construct);
  ushort* const offsets = Programs();
  for (int i = 0; i < mModelCount; ++i) {
    offsets[i] = info.GetModel(i).xc_;
  }
  CBasics::FastMemCopy(At(mProgram), context.mExtra, context.mExtraSize);
  TProxy* const proxies = Proxies();
  for (int i = 0; i < mModelCount; ++i) {
    ::new (static_cast< void* >(&proxies[i])) TProxy();
  }
}

CCharRender::~CCharRender() {
  TProxy* const proxies = Proxies();
  for (int i = 0; i < mModelCount; ++i) {
    proxies[i].~TProxy();
  }
  Shared().~CCharProxyExt();
}

bool CCharRender::InitCharacter(CChar& chr) { return true; }

inline void CCharRender::SetProxyActive(int model, bool active) {
  const uint bit = 1u << model;
  const uint now = uint(active) << model;
  if ((mActiveProxies & bit) != now) {
    mActiveProxies = (mActiveProxies & ~bit) | now;
    Proxies()[model]->SetActive(active);
  }
}

void CCharRender::UpdateProxyActive(CChar& chr, bool active) {
  for (uint bits = mUsedProxies; bits != 0;) {
    SetProxyActive(TakeHighestBit(bits), active);
  }
}

bool CCharRender::PreRender(CChar& chr, NAnim::EShouldRender render) {
  uint bits = mUsedProxies;
  if (bits == 0) {
    return false;
  }
  if (render != NAnim::kSR_Yes || !IsShown(chr)) {
    UpdateProxyActive(chr, false);
    return false;
  }
  short* const models = static_cast< short* >(__builtin_alloca(mModelCount * sizeof(short)));
  int count = 0;
  while (bits != 0) {
    const int model = TakeHighestBit(bits);
    SetProxyActive(model, true);
    models[count++] = model;
  }
  chr.BuildPose();
  CAnimRenderData* const data = chr.GetInfo()->AllocRenderData_Internal(chr.GetPose(), mRenderData);
  if (const CAABox* const bounds = mBounds->Update(&chr)) {
    data->SetBounds(*bounds);
  }
  mRenderData.Set(data);
  const CTransform4f xf = chr.GetModelToWorld();
  NAnimOp::SRenderProxyUpdateContext context = {&chr, &xf, &mRenderData};
  for (int i = 0; i < count; ++i) {
    NAnimOp::solve_op_stream(NAnimOp::sRenderFuncSet, Program(models[i]), &context, Proxies()[models[i]].get());
  }
  return true;
}

void CCharRender::SetSelectedModelIdx(CChar& chr, int model) {
  const short selected = model;
  if (selected == mSelectedModel || Shared().mScene.get() == nullptr) {
    return;
  }
  const uint keep = mAuxModels | (selected < 0 ? 0 : 1u << selected);
  mActiveProxies &= keep;
  mUsedProxies = keep;
  for (int i = 0; i < mModelCount; ++i) {
    TProxy& proxy = Proxies()[i];
    if (proxy.get() != nullptr && ((keep >> i) & 1) == 0) {
      proxy = TProxy();
    }
  }
  const CCharInfo& info = *chr.GetInfo();
  mSelectedModel = model;
  if (mSelectedModel < 0) {
    const int node = info.GetAbsContext().GetBlendSpaceNodeId();
    SetRenderBounds(NEW CAnimRenderBoundsDefault(node));
    return;
  }
  EnableModelIdx(chr, mSelectedModel);
  const int set = info.GetModel(model).x10_;
  CAnimRenderBounds* bounds;
  if (set < 0) {
    const int node = info.GetAbsContext().GetBlendSpaceNodeId();
    bounds = NEW CAnimRenderBoundsDefault(node);
  } else {
    rstl::vector< rstl::ncrc_ptr< CAnimCollisionPrimInst > > prims;
    info.GetCollision()->GetSet(set)->BuildSet(prims);
    bounds = NEW CAnimRenderBoundsPrim(prims);
  }
  SetRenderBounds(bounds);
}

void CCharRender::EnableModelIdx(CChar& chr, int model) {
  CCharProxyExt& shared = Shared();
  const CCharInfo& info = *chr.GetInfo();
  rstl::strong_ptr< IObjectStore > store;
  const CCharInfo::SModelNode& node = info.GetModel(model);
  CToken* token = node.mModel.get();
  if (token == nullptr) {
    store = CStoreManager::GetStoreById(shared.mStoreId).lock();
    token = NEW CToken(store->GetObj(CObjectTag('SMDL', node.mModelId, info.GetId(), nullptr)));
    token->Lock();
    node.SetModel(token);
  }
  if (token->HasLoaded() && node.mStaticBounds == nullptr) {
    node.InitStaticBounds(info, static_cast< TObjOwnerDerivedFromIObj< CRenderModel >* >(token->GetObj())->GetOwned()->GetBounds());
  }
  TProxy& proxy = Proxies()[model];
  if (proxy.get() == nullptr && shared.mScene.get() != nullptr && shared.mBuilder.get() != nullptr) {
    if (store.get() == nullptr) {
      store = CStoreManager::GetStoreById(shared.mStoreId).lock();
    }
    if (store.get() != nullptr) {
      const bool active = IsShown(chr);
      mActiveProxies = (mActiveProxies & ~(1u << model)) | (uint(active) << model);
      proxy = chr.CreateRenderProxy(*store, shared.mBuilder, model, active);
    }
  }
  mUsedProxies |= 1u << model;
}

void CCharRender::SetRenderBounds(CAnimRenderBounds* bounds) { mBounds.reset(bounds); }

inline void CCharRender::Drop(int model) {
  mActiveProxies &= ~(1u << model);
  mUsedProxies &= ~(1u << model);
}

bool CCharRender::EnableAuxModel(CChar& chr, int model, bool enable) {
  if (model < 0) {
    return false;
  }
  TProxy& proxy = Proxies()[model];
  if (enable) {
    mAuxModels |= 1u << model;
    if (proxy.get() == nullptr) {
      EnableModelIdx(chr, model);
    }
  } else {
    mAuxModels &= ~(1u << model);
    if (proxy.get() != nullptr) {
      Drop(model);
      proxy = TProxy();
    }
  }
  return true;
}

CCharRender::TProxy& CCharRender::RenderProxy(int model) {
  return model >= 0 && model < mModelCount ? Proxies()[model] : sNoProxy;
}

bool CCharRender::SetRenderProxy(int model, const TProxy& proxy) {
  if (model < 0 || model >= mModelCount) {
    return false;
  }
  Proxies()[model] = proxy;
  Drop(model);
  if (proxy.get() != nullptr) {
    mActiveProxies |= uint(proxy->IsActive()) << model;
    mUsedProxies |= 1u << model;
  }
  return true;
}

void CCharRender::ClearRenderProxy() {
  for (uint bits = mUsedProxies; bits != 0;) {
    const int model = TakeHighestBit(bits);
    TProxy& proxy = Proxies()[model];
    if (proxy.get() != nullptr) {
      proxy = TProxy();
    }
    Drop(model);
  }
}

void CCharRender::SetSceneGroupId(uchar id) {
  for (uint bits = mUsedProxies; bits != 0;) {
    if (CSkinnedModelSceneNodeProxy* const proxy = Proxies()[TakeHighestBit(bits)].get()) {
      proxy->SetGroupId(id);
    }
  }
}
