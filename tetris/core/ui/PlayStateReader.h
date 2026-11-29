#pragma once
#include <utility>
#include <vector>
using namespace std;

// 라운드 그림이 테트리스 상태를 읽는 창구. 칸 값은 -1(빈칸) 또는 ToyBlocks 블록 종류(0~6)
// 게임에서는 SessionPlayState(StageSession), 앨범 미리보기에서는 EmptyPlayState를 쓴다
class PlayStateReader {
public:
    inline static const int kCols = 10;
    inline static const int kRows = 20;
    using Cells = vector<pair<int, int>>;
    virtual ~PlayStateReader() = default;
    virtual int at(int x, int y) const = 0;
    virtual int current() const = 0;
    virtual Cells pieceCells() const = 0;
    virtual Cells ghostCells() const = 0;
    virtual Cells shape(int type) const = 0;
    virtual int next() const = 0;
    virtual const vector<int>& clearingRows() const = 0;
    virtual bool clearing() const = 0;
    virtual bool over() const = 0;
    virtual bool hasPiece() const = 0;
    virtual int pillAt(int x, int y) const = 0;
    virtual int piecePill() const = 0;
    virtual int piecePillIndex() const = 0;
    virtual int pillCount(int kind) const = 0;
    virtual bool hidden(int x, int y) const = 0;
    virtual bool marked(int x, int y) const = 0;
    // 로직이 정한 진행과 보스 상태. 그림은 이 값을 따라가기만 하고 직접 세지 않는다
    virtual int linesToNextPiece() const = 0;  // PhotoProgress: 다음 사진 조각까지 남은 줄
    virtual bool photoComplete() const = 0;    // PhotoProgress: 사진 4조각 완성
    virtual bool bossActive() const = 0;       // Boss::isActive()
    virtual int slowLeftMs() const = 0;        // 파란 약 감속이 남은 시간 (0이면 감속 아님)
};
