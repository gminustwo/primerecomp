#include "MetroidPrime/CSinglePathMazeMP1.hpp"

#include "Kyoto/CRandom16.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"

enum ESide { kS_Invalid = -1, kS_Top, kS_Right, kS_Bottom, kS_Left };

static const int skColumns = CSinglePathMazeMP1::skColumns;
static const int skRows = CSinglePathMazeMP1::skRows;
static const int skCells = skColumns * skRows;

static inline bool IsClosed(const SMazeCell& cell) {
  return !cell.mOpenTop && !cell.mOpenRight && !cell.mOpenBottom && !cell.mOpenLeft;
}

CSinglePathMazeMP1::CSinglePathMazeMP1(int enterCol, int enterRow, int targetCol, int targetRow)
: mRandom(0)
, mEnterColumn(enterCol)
, mEnterRow(enterRow)
, mTargetColumn(targetCol)
, mTargetRow(targetRow)
, mSolved(false) {}

void CSinglePathMazeMP1::CreateMaze(int seed) {
  int numCells = skCells - 1;
  int cellIdx = 0;

  mRandom = CRandom16(seed);
  mSolved = false;
  for (int i = 0; i < skCells; i++) {
    mCells[i] = SMazeCell();
  }

  ESide sides[4];
  while (numCells != 0) {
    int acc = 0;
    if (cellIdx - skColumns > 0 && IsClosed(mCells[cellIdx - skColumns])) {
      sides[acc++] = kS_Top;
    }
    if (cellIdx < skCells - 2 && (cellIdx + 1) % skColumns != 0 && IsClosed(mCells[cellIdx + 1])) {
      sides[acc++] = kS_Right;
    }
    if (cellIdx + skColumns <= skCells - 1 && IsClosed(mCells[cellIdx + skColumns])) {
      sides[acc++] = kS_Bottom;
    }
    if (cellIdx > 0 && cellIdx % skColumns != 0 && IsClosed(mCells[cellIdx - 1])) {
      sides[acc++] = kS_Left;
    }

    if (acc != 0) {
      numCells--;

      ESide side = sides[mRandom.Next() % static_cast< uint >(acc)];
      switch (side) {
      case kS_Top:
        mCells[cellIdx].mOpenTop = true;
        mCells[cellIdx - skColumns].mOpenBottom = true;
        cellIdx -= skColumns;
        break;
      case kS_Right:
        mCells[cellIdx].mOpenRight = true;
        mCells[cellIdx + 1].mOpenLeft = true;
        cellIdx++;
        break;
      case kS_Bottom:
        mCells[cellIdx].mOpenBottom = true;
        mCells[cellIdx + skColumns].mOpenTop = true;
        cellIdx += skColumns;
        break;
      case kS_Left:
        mCells[cellIdx].mOpenLeft = true;
        mCells[cellIdx - 1].mOpenRight = true;
        cellIdx--;
        break;
      }
      continue;
    }

    do {
      cellIdx++;
      if (cellIdx > skCells - 1) {
        cellIdx = 0;
      }
    } while (IsClosed(mCells[cellIdx]));
  }
}

const SMazeCell& CSinglePathMazeMP1::GetMazePoint(int col, int row) { return mCells[col + row * skColumns]; }

SMazeCell& CSinglePathMazeMP1::MazePoint(int col, int row) { return mCells[col + row * skColumns]; }

static inline int GetRandom(CRandom16& rand, int offset) {
  int tmp = rand.Next();
  return tmp - ((tmp / 5) * 5) + offset;
}

void CSinglePathMazeMP1::AddGimmicks() {
  if (!mSolved) {
    SolveMaze();
  }

  int gate1Idx = GetRandom(mRandom, 9);
  int gate2Idx = GetRandom(mRandom, 21);
  int gate3Idx = GetRandom(mRandom, 33);
  int puddle1Idx = GetRandom(mRandom, 13);
  int puddle2Idx = GetRandom(mRandom, 29);

  int prevCol = mEnterColumn;
  int prevRow = mEnterRow;
  ESide side = kS_Invalid;
  int idx = 0;
  int col = prevCol;
  int row = prevRow;

  while (col != mTargetColumn || row != mTargetRow) {
    if (idx == gate1Idx || idx == gate2Idx || idx == gate3Idx) {
      switch (side) {
      case kS_Top:
        MazePoint(col, row).mGateBottom = true;
        MazePoint(prevCol, prevRow).mGateTop = true;
        break;
      case kS_Right:
        MazePoint(col, row).mGateLeft = true;
        MazePoint(prevCol, prevRow).mGateRight = true;
        break;
      case kS_Bottom:
        MazePoint(col, row).mGateTop = true;
        MazePoint(prevCol, prevRow).mGateBottom = true;
        break;
      case kS_Left:
        MazePoint(col, row).mGateRight = true;
        MazePoint(prevCol, prevRow).mGateLeft = true;
        break;
      }
    }

    int curCol = col;
    int curRow = row;
    if (row > 0 && side != kS_Bottom && MazePoint(col, row).mOpenTop && MazePoint(col, row - 1).mOnPath) {
      side = kS_Top;
      row--;
    } else if (row < skRows - 1 && side != kS_Top && MazePoint(col, row).mOpenBottom &&
               MazePoint(col, row + 1).mOnPath) {
      side = kS_Bottom;
      row++;
    } else if (col > 0 && side != kS_Right && MazePoint(col, row).mOpenLeft && MazePoint(col - 1, row).mOnPath) {
      side = kS_Left;
      col--;
    } else if (col < skColumns - 1 && side != kS_Left && MazePoint(col, row).mOpenRight &&
               MazePoint(col + 1, row).mOnPath) {
      side = kS_Right;
      col++;
    } else {
      return;
    }

    if (idx == puddle1Idx || idx == puddle2Idx) {
      if (curCol == 0 || curRow == 0 || curCol == skColumns - 1 || curRow == skRows - 1) {
        if (idx == puddle1Idx) {
          puddle1Idx++;
        } else {
          puddle2Idx++;
        }
      } else {
        MazePoint(curCol, curRow).mPuddle = true;
        switch (side) {
        case kS_Top:
          MazePoint(col, row).mOpenBottom = false;
          MazePoint(curCol, curRow).mOpenTop = false;
          break;
        case kS_Right:
          MazePoint(col, row).mOpenLeft = false;
          MazePoint(curCol, curRow).mOpenRight = false;
          break;
        case kS_Bottom:
          MazePoint(col, row).mOpenTop = false;
          MazePoint(curCol, curRow).mOpenBottom = false;
          break;
        case kS_Left:
          MazePoint(col, row).mOpenRight = false;
          MazePoint(curCol, curRow).mOpenLeft = false;
          break;
        }
      }
    }

    idx++;
    prevCol = curCol;
    prevRow = curRow;
  }
}

void CSinglePathMazeMP1::SolveMaze() {
  int path[skCells];
  int pathIdx = 0;
  int targetRow = mTargetRow;
  int targetCol = mTargetColumn;
  int cellIdx = mEnterColumn + mEnterRow * skColumns;
  int max = targetCol + targetRow * skColumns;

  path[pathIdx++] = cellIdx;
  mCells[cellIdx].mChecked = true;

  while (cellIdx != max) {
    if (mCells[cellIdx].mOpenTop && !mCells[cellIdx - skColumns].mChecked) {
      path[pathIdx++] = cellIdx - skColumns;
    }
    if (mCells[cellIdx].mOpenRight && !mCells[cellIdx + 1].mChecked) {
      path[pathIdx++] = cellIdx + 1;
    }
    if (mCells[cellIdx].mOpenBottom && !mCells[cellIdx + skColumns].mChecked) {
      path[pathIdx++] = cellIdx + skColumns;
    }
    if (mCells[cellIdx].mOpenLeft && !mCells[cellIdx - 1].mChecked) {
      path[pathIdx++] = cellIdx - 1;
    }
    if (cellIdx == path[pathIdx - 1]) {
      pathIdx--;
    }
    cellIdx = path[pathIdx - 1];
    mCells[cellIdx].mChecked = true;
  }

  while (pathIdx--) {
    cellIdx = path[pathIdx];
    if (mCells[cellIdx].mChecked) {
      mCells[cellIdx].mOnPath = true;
    }
  }

  mSolved = true;
}
