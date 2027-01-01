#include "MetroidPrime/ScriptObjects/CScriptHUDMemoMP1.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/HUD/CSamusHudMP1.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "rstl/string.hpp"

CScriptHUDMemoMP1::CScriptHUDMemoMP1(const CEntityInfoMP1& info, const CHUDMemoParmsMP1& parms,
                                     EDisplayType displayType, uint message)
: CEntityMP1(info)
, mParms(parms)
, mDisplayType(displayType)
, mStringTable(message)
, mShown(false) {}

CScriptHUDMemoMP1::~CScriptHUDMemoMP1() {}

void CScriptHUDMemoMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                        CStateManager& mgr) {
  switch (msg) {
  case kSM_SetToZero:
    if (GetActive()) {
      switch (mDisplayType) {
      case kDT_ExtrasUnlocked:
        GameLogicMP1(mgr).EnterMessageScreen(mStringTable.GetLegacyId(), mParms.GetDisplayTime(), false,
                                             NMP1AudioSounds::SFXui_popup_extras_unlocked);
        break;
      case kDT_MessageBox:
        GameLogicMP1(mgr).EnterMessageScreen(mStringTable.GetLegacyId(), mParms.GetDisplayTime(), true,
                                             CObjectId::Invalid());
        break;
      default:
        if (mStringTable.GetLegacyId() != 0) {
          CSamusHudMP1::DisplayHudMemo(mStringTable.GetLegacyId(), 0, mParms);
        } else {
          CSamusHudMP1::DisplayHudMemo(rstl::u16string_l(u""), "", mParms);
        }
        break;
      }
      mShown = true;
    }
    break;
  case kSM_Deactivate:
    if (GetActive()) {
      if (mDisplayType == kDT_StatusMessage) {
        CSamusHudMP1::DisplayHudMemo(rstl::u16string_l(u""), "",
                                     CHUDMemoParmsMP1(0.f, false, true, false));
      }
      mShown = false;
    }
    break;
  default:
    break;
  }
  CEntityMP1::AcceptScriptMsg(msg, sender, mgr);
}

void CScriptHUDMemoMP1::Think(float dt, CStateManager& mgr) {}
