#include "board/Cell.h"

void Cell::fill(TetrominoType type) {
    m_filled = true;
    m_type = type;
    m_hasPill = false;
}

void Cell::fill(TetrominoType type, PillType pill) {
    fill(type);
    m_hasPill = true;
    m_pill = pill;
}

void Cell::clear() {
    m_filled = false;
    m_hasPill = false;
}
