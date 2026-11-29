#pragma once
#include "block/TetrominoType.h"
#include "medicine/PillType.h"

// 보드의 한 칸. 채워졌는지, 어떤 블록이 쌓였는지, 약이 붙어 있는지만 안다.
//     색은 화면이 블록 종류를 보고 정한다.
class Cell {
public:
    void fill(TetrominoType type);
    void fill(TetrominoType type, PillType pill);
    void clear();

    bool isFilled() const { return m_filled; }
    TetrominoType type() const { return m_type; }  // isFilled()가 true일 때만 의미가 있다
    bool hasPill() const { return m_hasPill; }
    PillType pill() const { return m_pill; }  // hasPill()이 true일 때만 의미가 있다

private:
    bool m_filled = false;
    TetrominoType m_type = TetrominoType::I;
    bool m_hasPill = false;
    PillType m_pill = PillType::Blue;
};
