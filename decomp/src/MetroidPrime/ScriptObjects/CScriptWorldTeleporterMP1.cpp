#include "MetroidPrime/ScriptObjects/CScriptWorldTeleporterMP1.hpp"

#include "Kyoto/Text/CStringTableMPT.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CTrilogyUtilMPT.hpp"
#include "MetroidPrime/CWorldTransitionIOWin.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/Player/CWorldStateMP1.hpp"

CScriptWorldTeleporterMP1::CScriptWorldTeleporterMP1(const CEntityInfoMP1& info, CObjectId world, CObjectId area)
: CEntityMP1(info)
, mWorldId(world)
, mAreaId(area)
, mType(kTT_NoTransition)
, mUpElevator(false)
, mInTransition(false)
, mFadeWhite(false)
, mStringId(CObjectId::Invalid()) {}

CScriptWorldTeleporterMP1::CScriptWorldTeleporterMP1(
    const CEntityInfoMP1& info, CObjectId world, CObjectId area, CObjectId playerCharacter,
    const rstl::string& character, const rstl::string& animation, const CVector3f& playerScale,
    CObjectId platformModel, const CVector3f& platformScale, CObjectId backgroundModel,
    const CVector3f& backgroundScale, bool upElevator, CObjectId sound, uchar volume, uchar panning)
: CEntityMP1(info)
, mWorldId(world)
, mAreaId(area)
, mType(kTT_Elevator)
, mUpElevator(upElevator)
, mInTransition(false)
, mFadeWhite(false)
, mStringId(CObjectId::Invalid()) {}

CScriptWorldTeleporterMP1::CScriptWorldTeleporterMP1(const CEntityInfoMP1& info, CObjectId world, CObjectId area,
                                                     CObjectId sound, uchar volume, uchar panning, CObjectId font,
                                                     CObjectId string, bool fadeWhite, float charFadeIn,
                                                     float charsPerSecond, float showDelay,
                                                     const rstl::string& text, bool b1, float f1, float f2,
                                                     float f3)
: CEntityMP1(info)
, mWorldId(world)
, mAreaId(area)
, mType(kTT_Text)
, mUpElevator(false)
, mInTransition(false)
, mFadeWhite(false)
, mStringId(string)
, x58_(text) {}

CScriptWorldTeleporterMP1::~CScriptWorldTeleporterMP1() {}

void CScriptWorldTeleporterMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  if (GetActive()) {
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    CGameState& gameState = mgr.GameState();
    switch (msg) {
    case kSM_SetToZero: {
      const CObjectId currentWorld = gpGameState->GetCurrentWorldId();
      gpGameState->SetCurrentWorldId(mWorldId);
      if (mWorldId != CObjectId::Invalid()) {
        TryEnableTransition(mgr);
        gpGameState->SetCurrentWorldId(mWorldId);
        gpGameState->CurrentWorldState().SetDesiredAreaAssetId(mAreaId);
        CGameState::ContinueWithNewInitialState(gameState, CGameState::SInitialState(mAreaId));
        logic.SetXc10_1(true);
        mgr.GameInstanceState()->QuitGame(NGameInstanceState::EQuitReason(7));
      } else {
        mInTransition = false;
        gpGameState->SetCurrentWorldId(currentWorld);
      }
      break;
    }
    case kSM_Play:
      TryEnableTransition(mgr);
      break;
    case kSM_Stop:
      mInTransition = false;
      break;
    default:
      break;
    }
  }
  CEntityMP1::AcceptScriptMsg(msg, sender, mgr);
}

void CScriptWorldTeleporterMP1::TryEnableTransition(CStateManager& mgr) {
  if (mInTransition) {
    return;
  }

  if (mType == kTT_Elevator) {
    CWorldTransitionIOWin::EnableTransition(mUpElevator ? CWorldTransitionIOWin::kED_Up
                                                        : CWorldTransitionIOWin::kED_Down);
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    const CTrilogyUtilMPT::ESamusBeam beam =
        static_cast< CTrilogyUtilMPT::ESamusBeam >(logic.GetPlayerState()->GetSamusBeamMPT());
    const CTrilogyUtilMPT::ESamusSuit suit =
        static_cast< CTrilogyUtilMPT::ESamusSuit >(logic.GetPlayerState()->GetSamusSuitMPT());
    CWorldTransitionIOWin::UpdatePlayerWeapon(CTrilogyUtilMPT::GetDataEnumForBeam(beam));
    CWorldTransitionIOWin::UpdatePlayerSuit(CTrilogyUtilMPT::GetDataEnumForSuit(suit));
    mInTransition = true;
  } else if (mType == kTT_Text) {
    CWorldTransitionIOWin::EnableTextTeleport(
        CStringTableMPT::BuildStringIdFromLegacyId(CTrilogyUtilMPT::GetLegacyIdFromObjectId(mStringId)),
        CObjectId::Invalid());
    mInTransition = true;
  }
}
