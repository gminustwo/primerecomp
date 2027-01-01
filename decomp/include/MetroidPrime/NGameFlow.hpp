#pragma once

namespace NGameFlow {

// Where the game is. The names come from the hub's actions.
enum EGameFlowState {
  kGFS_None = -1,
  kGFS_Gameplay,
  kGFS_PauseMenu,
  kGFS_ScanComplete,
  kGFS_SavePointMenu,
  kGFS_Tutorial,
  kGFS_Cinematic,
  kGFS_FrontEnd,
  kGFS_NewGameFE,
  kGFS_EndGame,
};

// What the game does as a whole. The names come from the hub's actions.
enum EGameFlowEvents {
  kGFE_None = -1,
  kGFE_EnterGameplay,
  kGFE_ResumeGameplay,
  kGFE_ExitGameplay,
  kGFE_EnterPauseMenu,
  kGFE_ClosePauseMenu,
  kGFE_ExitPauseMenu,
  kGFE_EnterScanComplete,
  kGFE_ExitScanComplete,
  kGFE_EnterSavePointMenu,
  kGFE_CloseSavePointMenu,
  kGFE_ExitSavePointMenu,
  kGFE_EnterTutorial,
  kGFE_ExitTutorial,
  kGFE_EnterCinematic,
  kGFE_ExitCinematic,
  kGFE_EnterFrontEnd,
  kGFE_ExitFrontEnd,
  kGFE_EnterNewGameFE,
  kGFE_ExitNewGameFE,
  kGFE_EnterEndGame,
  kGFE_ExitEndGame,
  kGFE_LoadPauseMenu,
  kGFE_UnloadPauseMenu,
  kGFE_LoadFrontEnd,
  kGFE_UnloadFrontEnd,
};

// What it is told to do. Their names are not known yet.
enum EGameFlowMessages {
  kGFM_None = -1,
  kGFM_Unknown0,
  kGFM_Unknown1,
  kGFM_Unknown2,
  kGFM_Unknown3,
  kGFM_Unknown4,
  kGFM_Unknown5,
  kGFM_Unknown6,
  kGFM_Unknown7,
  kGFM_Unknown8,
  kGFM_Unknown9,
  kGFM_Unknown10,
  kGFM_Unknown11,
  kGFM_Unknown12,
  kGFM_Unknown13,
  kGFM_Unknown14,
  kGFM_Unknown15,
  kGFM_Unknown16,
  kGFM_Unknown17,
  kGFM_Unknown18,
  kGFM_Unknown19,
  kGFM_Unknown20,
  kGFM_Unknown21,
  kGFM_Unknown22,
  kGFM_Unknown23,
};

} // namespace NGameFlow
