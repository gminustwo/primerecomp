#pragma once

#include "types.h"

namespace NGuiUtils {

enum ETraversalMode { kTM_ChildrenAndSiblings, kTM_Children, kTM_Single };

enum EJustificationH { kJH_Left, kJH_Center, kJH_Right };
enum EJustificationV { kJV_Top, kJV_Center, kJV_Bottom };

// What the player did, for the widgets that react to it.
struct SWidgetInput {
  int mController;
  float mTime;
  bool mUp;
  bool mDown;
  bool mLeft;
  bool mRight;
  bool mAccept;
  bool mCancel;
};
CHECK_SIZEOF(SWidgetInput, 0x10);

} // namespace NGuiUtils
