#include "Kyoto/Graphics/NVertAnimUtil.hpp"

namespace NVertAnimUtil {
CVertAnimUserNotify::CVertAnimUserNotify() : mType(kVUN_None), mClip(0), mPlaylistIndex(0) {}

CVertAnimUserNotify::CVertAnimUserNotify(const EVertAnimUserNotifyType& type, uint clip, uint playlistIndex)
: mType(type), mClip(clip), mPlaylistIndex(playlistIndex) {}

EVertAnimUserNotifyType CVertAnimUserNotify::GetNotifyType() const { return mType; }

uint CVertAnimUserNotify::GetClipIndex() const { return mClip; }

uint CVertAnimUserNotify::GetPlaylistIndex() const { return mPlaylistIndex; }
} // namespace NVertAnimUtil
