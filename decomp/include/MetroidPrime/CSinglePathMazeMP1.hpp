#pragma once

#include "Kyoto/CRandom16.hpp"
#include "types.h"

struct SMazeCell {
  inline SMazeCell()
  : mOpenTop(false)
  , mOpenRight(false)
  , mOpenBottom(false)
  , mOpenLeft(false)
  , mGateTop(false)
  , mGateRight(false)
  , mGateBottom(false)
  , mGateLeft(false)
  , mPuddle(false)
  , mOnPath(false)
  , mChecked(false) {}

  bool mOpenTop : 1;
  bool mOpenRight : 1;
  bool mOpenBottom : 1;
  bool mOpenLeft : 1;
  bool mGateTop : 1;
  bool mGateRight : 1;
  bool mGateBottom : 1;
  bool mGateLeft : 1;
  bool mPuddle : 1;
  bool mOnPath : 1;
  bool mChecked : 1;
};
CHECK_SIZEOF(SMazeCell, 0x2);

// A maze whose walls leave one way through.
class CSinglePathMazeMP1 {
public:
  static constexpr int skColumns = 9;
  static constexpr int skRows = 7;

  CSinglePathMazeMP1(int enterColumn, int enterRow, int targetColumn, int targetRow);
  void CreateMaze(int seed);
  const SMazeCell& GetMazePoint(int column, int row);
  SMazeCell& MazePoint(int column, int row);
  void AddGimmicks();
  void SolveMaze();

private:
  CRandom16 mRandom;
  SMazeCell mCells[skRows * skColumns];
  int mEnterColumn;
  int mEnterRow;
  int mTargetColumn;
  int mTargetRow;
  bool mSolved : 1;
};
CHECK_SIZEOF(CSinglePathMazeMP1, 0x98);
