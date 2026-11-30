#pragma once
#include <string>
#include "common/Command.h"
#include "ui/HouseScene.h"
#include "ui/SixelEncoder.h"
#include "ui/View.h"
using namespace std;

// 집 오프닝. stage 0은 사탕, stage 1은 샌드위치를 먹고 서재에서 앨범을 집으면 finished()가 true가 된다
class PrologueView : public View {
public:
    inline static const int kScale = 2;
    inline static const int kFrameMs = 100;
    explicit PrologueView(Point origin);
    void start(int stage);
    void handle(Command command);
    void update(int dtMs) override;
    void draw(Console& console) const override;
    bool finished() const { return m_house.finished(); }
    int stage() const { return m_house.stage(); }
    const Frame& frame() const { return m_frame; }
private:
    void render() const;
    void drawSkipButton() const;  // ESC를 누르면 이야기를 건너뛴다는 버튼
    HouseScene m_house;
    int m_t = 0;
    int m_accMs = 0;
    mutable Frame m_frame;
    mutable int m_drawnT = -1;
    mutable string m_sixel;
    SixelEncoder m_encoder;
};
