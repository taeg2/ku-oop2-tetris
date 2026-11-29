#pragma once
#include <memory>
#include <string>
#include <vector>
#include "play/IGameEventListener.h"
#include "play/StageSession.h"
#include "ui/RoundScene.h"
#include "ui/SessionPlayState.h"
#include "ui/SixelEncoder.h"
#include "ui/View.h"
using namespace std;

// Stage 1 플레이 화면 (호수, 부엌, 해변, 침실). EventBus에 구독해야 줄 삭제와 사진 완성을 받는다
// 장면은 wantsPause()가 true인 동안 블록 진행을 멈추고, 라운드가 끝나면 앨범을 연다
class StageArtView : public View, public IGameEventListener {
public:
    inline static const int kScale = 2;
    inline static const int kFrameMs = 100;
    StageArtView(Point origin, const StageSession& session, int linesPerRound);  // linesPerRound: 라운드 하나를 끝내는 실제 줄 수
    void update(int dtMs) override;
    void draw(Console& console) const override;
    void onEvent(const GameEvent& event) override;
    bool wantsPause() const;  // 줄 삭제 연출이나 라운드 끝 연출 중이면 true
    const Frame& frame() const { return m_frame; }
    void render() const;
private:
    RoundScene& round() const { return *m_rounds[static_cast<size_t>(m_round)]; }
    int linesInRound() const;  // 지금 라운드(사진 조각)에 채운 실제 줄 수. PhotoProgress에서 읽는다
    void applyProgress(int lines);
    SessionPlayState m_state;
    vector<unique_ptr<RoundScene>> m_rounds;
    int m_round = 0;  // 화면에 그리는 라운드. 로직의 PieceFilled를 받고, 끝 연출이 끝나면 넘긴다
    int m_visual = 0, m_linesPerRound = 3;
    int m_seenLines = 0;  // 마지막으로 그림에 반영한 linesInRound() 값
    int m_clearRow = 0, m_clearCount = 1;  // 마지막 LinesCleared의 줄 위치와 개수 (그림 효과 위치용)
    int m_t = 0;
    int m_accMs = 0;
    int m_flashT = -1;
    bool m_advance = false;
    mutable Frame m_frame;  // draw()는 const라서 그림 캐시는 mutable로 둔다
    mutable int m_drawnT = -1;
    mutable string m_sixel;
    SixelEncoder m_encoder;
};
