#include "Kyoto/Input/CControllerGamepadData.hpp"

enum {
  kButtonsOfAController = 45, // the others belong to other devices: a guess
  kSticks = 4,
  kFirstTouchAxis = 8,
  kEndTouchAxis = 14
};

static const float skSmallestInput = 0.00001f;

CControllerButton::CControllerButton(CInputStream& in) {
  mHeld = in.ReadBool();
  mPressed = in.ReadBool();
  mReleased = in.ReadBool();
}

void CControllerButton::PutTo(COutputStream& out) const {
  out.WriteBool(mHeld);
  out.WriteBool(mPressed);
  out.WriteBool(mReleased);
}

void CControllerButton::Clear() { Reset(); }

bool CControllerAxis::operator==(const CControllerAxis& other) const {
  return mChange == other.mChange && mValue == other.mValue && mChangeScale == other.mChangeScale &&
         mValueScale == other.mValueScale;
}

void CControllerAxis::Clear() {
  mChange = 0.f;
  mValue = 0.f;
}

CControllerGamepadData::CControllerGamepadData()
: x0_(false)
, x1_(false)
, mAnyLeftMotion(false)
, mAnyRightMotion(false)
, mCursorPosition(0.f, 0.f)
, xc_(0)
, mAxes(rstl::kRV_DefaultConstructAll)
, mButtons(rstl::kRV_DefaultConstructAll)
, x34c_(rstl::kRV_DefaultConstructAll)
, mTouches(rstl::kRV_DefaultConstructAll) {}

// A count, which has no sign here, and then the items.
template < typename T, int N >
static inline void GetAll(rstl::reserved_vector< T, N >& items, CInputStream& in) {
  const uint count = in.ReadUint32();
  for (uint i = 0; i < count; ++i) {
    items.push_back(in.Get< T >());
  }
}

CControllerGamepadData::CControllerGamepadData(CInputStream& in)
: x0_(false)
, x1_(false)
, mAnyLeftMotion(false)
, mAnyRightMotion(false)
, mCursorPosition(0.f, 0.f)
, xc_(0) {
  in.ReadUint32(); // a kind and a version, which nothing looks at
  in.ReadUint32();
  x0_ = in.ReadBool();
  x1_ = in.ReadBool();
  mAnyLeftMotion = in.ReadBool();
  mAnyRightMotion = in.ReadBool();
  const float x = in.ReadReal32();
  const float y = in.ReadReal32();
  mCursorPosition = CVector2f(x, y);
  xc_ = in.ReadInt32();
  GetAll(mAxes, in);
  GetAll(mButtons, in);
  GetAll(x34c_, in);
  GetAll(mTouches, in);
}

CControllerAxis::CControllerAxis(CInputStream& in)
: mChange(in.ReadReal32()), mValue(in.ReadReal32()), mChangeScale(in.ReadReal32()), mValueScale(in.ReadReal32()) {}

CControllerGamepadData::~CControllerGamepadData() {}

template < typename T, int N >
static inline void PutAll(const rstl::reserved_vector< T, N >& items, COutputStream& out) {
  out.WriteInt32(items.size());
  for (const T& item : items) {
    item.PutTo(out);
  }
}

void CControllerGamepadData::PutTo(COutputStream& out) const {
  out.WriteUint32('CGPD');
  out.WriteUint32(1);
  out.WriteBool(x0_);
  out.WriteBool(x1_);
  out.WriteBool(mAnyLeftMotion);
  out.WriteBool(mAnyRightMotion);
  out.WriteReal32(mCursorPosition.GetX());
  out.WriteReal32(mCursorPosition.GetY());
  out.WriteInt32(xc_);
  PutAll(mAxes, out);
  PutAll(mButtons, out);
  PutAll(x34c_, out);
  PutAll(mTouches, out);
}

bool CControllerGamepadData::IsCloseEnough(const CControllerGamepadData& other) const {
  if (x0_ != other.x0_ || x1_ != other.x1_) {
    return false;
  }
  for (int i = 0; i < kSticks; ++i) {
    if (!(mAxes[i] == other.mAxes[i])) {
      return false;
    }
  }
  for (int i = 0; i < kButtonsOfAController; ++i) {
    if (!mButtons[i].IsSame(other.mButtons[i])) {
      return false;
    }
  }
  for (int i = 0; i < 5; ++i) {
    if (!mTouches[i].IsSame(other.mTouches[i])) {
      return false;
    }
  }
  return true;
}

void CControllerGamepadData::ClearTouchScreenData() {
  for (CControllerButton& touch : mTouches) {
    touch.Reset();
  }
  for (int i = kFirstTouchAxis; i < kEndTouchAxis; ++i) {
    mAxes[i] = CControllerAxis();
  }
}

void CControllerGamepadData::ClearButtonStates() {
  for (CControllerButton& button : mButtons) {
    button.Reset();
  }
  for (CControllerButton& button : x34c_) {
    button.Reset();
  }
}

void CControllerGamepadData::ClearAxes() {
  for (CControllerAxis& axis : mAxes) {
    axis.Clear();
  }
}

bool CControllerGamepadData::HasAnyPhysicalInput() const {
  for (int i = 0; i < kButtonsOfAController; ++i) {
    if (mButtons[i].HasAny()) {
      return true;
    }
  }
  for (const CControllerButton& touch : mTouches) {
    if (touch.HasAny()) {
      return true;
    }
  }
  for (int i = 0; i < kSticks; ++i) {
    if (!(__builtin_fabsf(mAxes[i].GetValue()) < skSmallestInput)) {
      return true;
    }
  }
  for (int i = kFirstTouchAxis; i < kEndTouchAxis; ++i) {
    if (!(__builtin_fabsf(mAxes[i].GetChange()) < skSmallestInput)) {
      return true;
    }
  }
  return false;
}

bool CControllerGamepadData::HasAnyLeftMotionInput() const { return mAnyLeftMotion; }

bool CControllerGamepadData::HasAnyRightMotionInput() const { return mAnyRightMotion; }
