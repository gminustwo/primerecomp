#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CRender2D.hpp"
#include "Kyoto/Graphics/CRenderJobMsg.hpp"
#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "Kyoto/Graphics/NRenderColorAccessibility.hpp"
#include "Kyoto/Graphics/NRenderTargets.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/NMaterialNV12.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/NMovie_NX.hpp"
#include "rstl/intrusive_list.hpp"
#include "rstl/new.hpp"

// The game has no names for these classes.
namespace {

// One part of a picture: its brightness, or its two colors at half the size.
struct SPlane {
  inline SPlane() : mPixels(nullptr), mWidth(0), mHeight(0) {}

  const uchar* mPixels;
  int mWidth;
  int mHeight;
};
CHECK_SIZEOF(SPlane, 0x10);

// What the graphics thread gets to draw.
struct SFrame {
  inline SFrame() : mTransform(CMatrix4f::skIdentity), mUsers(0) {}
  inline void AddUser() { __atomic_fetch_add(&mUsers, 1, __ATOMIC_ACQ_REL); }
  inline void RemoveUser() { __atomic_fetch_sub(&mUsers, 1, __ATOMIC_ACQ_REL); }
  inline bool IsUsed() const { return __atomic_load_n(&mUsers, __ATOMIC_ACQUIRE) != 0; }

  SPlane mLuma;
  SPlane mChroma;
  CMatrix4f mTransform; // to red, green and blue
  uchar mUsers;         // messages on their way
};
CHECK_SIZEOF(SFrame, 0x68);

typedef TRenderJobMsg1< 0, SFrame*, 'STMV' > TShowFrameMsg;

rstl::ncrc_ptr< CGraphicsTextureToken > build_texture(const uchar* pixels, uint width, uint height, ETextureFormat format) {
  SBuildTextureParams params(kTT_2D, format, EMultiSample(0), width, height, 1, 0xff, 1, 2,
                             SBuildTextureSamplerParams::Simple(ETextureFilter(1), ETextureWrap(0),
                                                                SBuildTextureSamplerParams::skDefaultBorder));
  const rstl::auto_ptr< uchar > data(const_cast< uchar* >(pixels), false);
  params.mMips.reserve(1);
  params.mMips.push_back(STextureMip(data, width * height * uint(NTextureFormat::get_bytes_per_block(format))));
  return CGraphicsUtil::BuildTexture(params);
}

// Draws a frame over the whole picture.
class CVideoRenderJob : public IRenderJob {
public:
  ~CVideoRenderJob() override {}

  void Execute(CRenderManager&, CScene*) override {}
  void HandleMsg(CRenderManager& manager, const CRenderJobMsg& msg) override;
};
CHECK_SIZEOF(CVideoRenderJob, 0x8);

void CVideoRenderJob::HandleMsg(CRenderManager&, const CRenderJobMsg& msg) {
  if (msg.GetMsg() != 0) {
    return;
  }
  CGraphicsDeviceContext& context = CGraphicsServerDevice::DefaultContext();
  SFrame* const frame = TShowFrameMsg::Get(msg);
  if (frame == nullptr) {
    return;
  }
  context.ResetToSaneState(CResetToSaneStateFlags(0xff));
  context.BindFrameBuffer(*NRenderTargets::get_main_frame_buffer());
  CRender2D::BindState(context, kBM_Opaque);
  CRender2D::SetupTransforms(context.TransformCache());
  context.ClearTarget(CClearTargets(uchar(7)));
  {
    const rstl::ncrc_ptr< CGraphicsTextureToken > luma =
        build_texture(frame->mLuma.mPixels, frame->mLuma.mWidth, frame->mLuma.mHeight, kTFmt_R8Unorm);
    const rstl::ncrc_ptr< CGraphicsTextureToken > chroma =
        build_texture(frame->mChroma.mPixels, frame->mChroma.mWidth, frame->mChroma.mHeight, kTFmt_Rg8Unorm);
    const rstl::single_ptr< CMaterialInstanceData > material =
        NMaterialNV12::build_nv12_instance(luma, chroma, frame->mTransform);
    CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly(CGraphicsServerDevice::DefaultContext(), *material);
    frame->RemoveUser();
  }
  NRenderColorAccessibility::apply_color_blind_lut(NRenderColorAccessibility::kCRM_IfColorBlind,
                                                   NRenderColorAccessibility::kFBT_Bound);
  context.UnBindFrameBuffer();
  context.ResetToSaneState(CResetToSaneStateFlags(0xff));
}

// How the decoder names the kinds of colors; the names are guesses.
enum EColorSpace { kCS_Bt601, kCS_Bt601Full, kCS_Bt709, kCS_Bt709Full, kCS_Bt601Too };

inline const CMatrix4f& get_color_transform(int space) {
  switch (space) {
  case kCS_Bt601:
  case kCS_Bt601Too: {
    static const CMatrix4f skTransform(1.16438353f, 0.f, 1.59602666f, 0.0627451017f,           //
                                       1.16438353f, -0.391762286f, -0.812967658f, 0.501960814f, //
                                       1.16438353f, 2.01723194f, 0.f, 0.501960814f,            //
                                       0.f, 0.f, 0.f, 0.f);
    return skTransform;
  }
  case kCS_Bt601Full: {
    static const CMatrix4f skTransform(1.f, 0.f, 1.40199995f, 0.f,                       //
                                       1.f, -0.344136298f, -0.714136302f, 0.501960814f, //
                                       1.f, 1.77199996f, 0.f, 0.501960814f,             //
                                       0.f, 0.f, 0.f, 0.f);
    return skTransform;
  }
  case kCS_Bt709: {
    static const CMatrix4f skTransform(1.16438353f, 0.f, 1.79274106f, 0.0627451017f,            //
                                       1.16438353f, -0.213248596f, -0.532909274f, 0.501960814f, //
                                       1.16438353f, 2.11240172f, 0.f, 0.501960814f,             //
                                       0.f, 0.f, 0.f, 0.f);
    return skTransform;
  }
  case kCS_Bt709Full: {
    static const CMatrix4f skTransform(1.f, 0.f, 1.5748f, 0.f,                          //
                                       1.f, -0.18732427f, -0.46812427f, 0.501960814f, //
                                       1.f, 1.8556f, 0.f, 0.501960814f,               //
                                       0.f, 0.f, 0.f, 0.f);
    return skTransform;
  }
  default:
    return CMatrix4f::skIdentity;
  }
}

class CVideoPlayer : public NMovie::IPlayer {
public:
  inline CVideoPlayer(int bufferSize, int alignment)
  : mAllocator(long(bufferSize) + sizeof(SPiece), alignment, 0, 1)
  , mLastTime(0)
  , mEnded(false)
  , mJob(rstl::ncrc_ptr< IRenderJobBuilder >(rstl::make_ncrc_ptr< CTemplatedRenderJobBuilder< CVideoRenderJob > >())) {}
  ~CVideoPlayer() override;

  NMovie::SBuffer* GetBuffer() override;
  void QueueBuffer(NMovie::SBuffer* buffer) override;
  bool Play(long time, long& played) override;
  void Pause() override {}
  void Render() override;
  bool IsFinished() const override { return mEnded; }

private:
  enum EFlush { kF_No, kF_Yes };

  // At the end of the memory it stands for.
  struct SPiece : NMovie::SBuffer, SFrame, rstl::intrusive_list_hook< SPiece, 0, true > {
    inline SPiece(void* memory, ulong size) : NMovie::SBuffer(memory, size) {}
    // Finds the picture in the decoder's memory.
    inline bool Prepare();
  };
  typedef rstl::intrusive_list< rstl::intrusive_inheritance_hook_accessor< rstl::intrusive_list_hook< SPiece, 0, true > > > TPieces;

  static inline SPiece* TakeFirst(TPieces& pieces) {
    SPiece* const piece = pieces.first();
    if (piece != nullptr) {
      pieces.remove(*piece);
    }
    return piece;
  }
  // Each hands one piece on and tells whether there was something to do.
  inline bool UpdateQueued(EFlush flush);
  inline bool UpdateWaiting(long time, EFlush flush);
  inline bool UpdateReady(EFlush flush);
  inline bool UpdateShown(EFlush flush);
  inline bool UpdateDone();
  bool Update(long time, EFlush flush);

  NMovie::CBlockAllocator mAllocator;
  TPieces mGiven;
  TPieces mQueued;
  TPieces mWaiting; // for their time
  TPieces mReady;
  TPieces mShown;
  TPieces mDone;
  long mLastTime;
  bool mEnded;
  CRenderJobProxy mJob;
};
CHECK_SIZEOF(CVideoPlayer, 0xf8);

CVideoPlayer::~CVideoPlayer() {
  while (Update(0, kF_Yes)) {
  }
}

NMovie::SBuffer* CVideoPlayer::GetBuffer() {
  void* const block = mAllocator.Alloc();
  if (block == nullptr) {
    return nullptr;
  }
  const ulong size = mAllocator.GetBlockSize() - sizeof(SPiece);
  SPiece* const piece = ::new (static_cast< uchar* >(block) + size) SPiece(block, size);
  mGiven.push_back(*piece);
  return piece;
}

void CVideoPlayer::QueueBuffer(NMovie::SBuffer* buffer) {
  SPiece& piece = *static_cast< SPiece* >(buffer);
  mGiven.remove(piece);
  mQueued.push_back(piece);
}

bool CVideoPlayer::Play(long time, long&) { return Update(time, kF_No); }

void CVideoPlayer::Render() {
  if (SPiece* const piece = TakeFirst(mReady)) {
    mShown.push_back(*piece);
  }
  if (!mShown.empty()) {
    SFrame& frame = *mShown.last();
    frame.AddUser();
    mJob.SendMsg(TShowFrameMsg::Build(&frame));
  }
}

bool CVideoPlayer::SPiece::Prepare() {
  int width = 0;
  int height = 0;
  int lumaOffset = 0;
  int chromaOffset = 0;
  if (!mInfo.FindInt32("width", &width) || !mInfo.FindInt32("height", &height) || !mInfo.FindInt32("nv12-y-offset", &lumaOffset) ||
      !mInfo.FindInt32("nv12-uv-offset", &chromaOffset)) {
    return false;
  }
  int space = 0;
  if (!mFormat.FindInt32("nv12-colorspace", &space)) {
    space = kCS_Bt709;
  }
  mLuma.mPixels = mData.Base() + lumaOffset;
  mLuma.mWidth = width;
  mLuma.mHeight = height;
  mChroma.mPixels = mData.Base() + chromaOffset;
  mChroma.mWidth = width / 2;
  mChroma.mHeight = height / 2;
  mTransform = get_color_transform(space);
  return true;
}

bool CVideoPlayer::UpdateQueued(EFlush flush) {
  SPiece* const piece = TakeFirst(mQueued);
  if (piece == nullptr) {
    return false;
  }
  if (flush != kF_Yes && piece->mIndex >= 0 && piece->mData.Base() != nullptr && piece->mData.Size() != 0 && piece->Prepare() &&
      piece->mTime >= mLastTime) {
    mLastTime = piece->mTime;
    mWaiting.push_back(*piece);
  } else {
    mDone.push_back(*piece);
  }
  return true;
}

bool CVideoPlayer::UpdateWaiting(long time, EFlush flush) {
  SPiece* const piece = TakeFirst(mWaiting);
  if (piece == nullptr) {
    return false;
  }
  if (flush == kF_Yes) {
    mDone.push_back(*piece);
  } else if (piece->mTime <= time) {
    mReady.push_back(*piece);
  } else {
    mWaiting.push_front(*piece);
    return false;
  }
  return true;
}

bool CVideoPlayer::UpdateReady(EFlush flush) {
  SPiece* const piece = TakeFirst(mReady);
  if (piece == nullptr) {
    return false;
  }
  // Only the newest one is shown.
  if (flush == kF_Yes || !mReady.empty()) {
    mDone.push_back(*piece);
    return true;
  }
  mReady.push_front(*piece);
  return false;
}

bool CVideoPlayer::UpdateShown(EFlush flush) {
  SPiece* const piece = TakeFirst(mShown);
  if (piece == nullptr) {
    return false;
  }
  if (piece->IsUsed()) {
    mShown.push_front(*piece);
    return flush == kF_Yes;
  }
  // The last one stays until the next has been drawn.
  if (flush == kF_Yes || (!mShown.empty() && !mShown.first()->IsUsed())) {
    mDone.push_back(*piece);
    return true;
  }
  mShown.push_front(*piece);
  return false;
}

bool CVideoPlayer::UpdateDone() {
  SPiece* const piece = TakeFirst(mDone);
  if (piece == nullptr) {
    return false;
  }
  mEnded = mEnded || (piece->mFlags & NMovie::SBuffer::kF_EndOfStream) != 0;
  void* const block = reinterpret_cast< uchar* >(piece) - mAllocator.GetBlockSize() + sizeof(SPiece);
  piece->~SPiece();
  mAllocator.Free(block);
  return true;
}

bool CVideoPlayer::Update(long time, EFlush flush) {
  bool busy = UpdateQueued(flush);
  busy |= UpdateWaiting(time, flush);
  busy |= UpdateReady(flush);
  busy |= UpdateShown(flush);
  busy |= UpdateDone();
  return busy;
}

} // namespace

rstl::single_ptr< NMovie::IPlayer > NMovie::make_video_player(int bufferSize, int alignment, int) {
  return rstl::single_ptr< IPlayer >(new ("NA", nullptr) CVideoPlayer(bufferSize, alignment));
}
