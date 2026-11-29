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

// 플레이 화면 (12개 라운드 그림). EventBus에 구독해야 줄 삭제와 사진 조각 완성을 받는다
// 진행(라운드 안에서 지운 줄 수)은 세지 않고 StageSession의 PhotoProgress를 읽어서 그림 칸 수로 늘려 그린다
// 장면은 wantsPause()가 true인 동안 블록 진행을 멈추고, 라운드가 끝나면 앨범을 연다
class StageArtView : public View, public IGameEventListener {
public:
    inline static const int kScale = 2;
    inline static const int kFrameMs = 100;
    StageArtView(Point origin, const StageSession& session);
    void showRound(int slot);  // 그릴 라운드 (stage * 4 + 칸). 바뀌면 그 라운드 그림을 처음부터 시작한다
    void update(int dtMs) override;
    void draw(Console& console) const override;
    void onEvent(const GameEvent& event) override;
    bool wantsPause() const;  // 줄 삭제 연출이나 라운드 끝 연출 중이면 true (끝 연출이 끝나면 false)
    const Frame& frame() const { return m_frame; }
private:
    void render() const;
    RoundScene& round() const { return *m_rounds[static_cast<size_t>(m_round)]; }
    SessionPlayState m_state;
    vector<unique_ptr<RoundScene>> m_rounds;
    int m_round = 0;
    const StageSession& m_session;
    int m_visual = 0;  // 이번 라운드 그림이 보여 준 진행 칸 수 (0 ~ goal())
    int m_t = 0;
    int m_accMs = 0;
    int m_flashT = -1;
    bool m_advance = false;  // 조각이 채워져 라운드 끝 연출 중
    bool m_ended = false;    // 끝 연출까지 끝나 장면이 앨범으로 넘어가기를 기다린다
    mutable Frame m_frame;  // draw()는 const라서 그림 캐시는 mutable로 둔다
    mutable int m_drawnT = -1;
    mutable string m_sixel;
    SixelEncoder m_encoder;
};
