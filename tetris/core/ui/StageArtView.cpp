#include "ui/StageArtView.h"
#include "common/GameConfig.h"
#include "ui/BeachRound.h"
#include "ui/BedroomRound.h"
#include "ui/KitchenRound.h"
#include "ui/LakeRound.h"
#include "ui/ClassroomRound.h"
#include "ui/SoccerRound.h"
#include "ui/UniRound.h"
#include "ui/InterviewRound.h"
#include "ui/OfficeRound.h"
#include "ui/WeddingRound.h"
#include "ui/NurseryRound.h"
#include "ui/FadingRound.h"
using namespace std;

StageArtView::StageArtView(Point origin, const StageSession& session) : View(origin), m_state(session), m_session(session) {
    m_rounds.push_back(make_unique<LakeRound>());
    m_rounds.push_back(make_unique<KitchenRound>());
    m_rounds.push_back(make_unique<BeachRound>());
    m_rounds.push_back(make_unique<BedroomRound>());
    m_rounds.push_back(make_unique<ClassroomRound>());
    m_rounds.push_back(make_unique<SoccerRound>());
    m_rounds.push_back(make_unique<UniRound>());
    m_rounds.push_back(make_unique<InterviewRound>());
    m_rounds.push_back(make_unique<OfficeRound>());
    m_rounds.push_back(make_unique<WeddingRound>());
    m_rounds.push_back(make_unique<NurseryRound>());
    m_rounds.push_back(make_unique<FadingRound>());
    for (auto& r : m_rounds) r->reset();
}
void StageArtView::update(int dtMs) {
    View::update(dtMs);
    m_accMs += dtMs;
    while (m_accMs >= kFrameMs) {
        m_accMs -= kFrameMs;
        ++m_t;
        if (m_state.clearing()) { if (m_flashT < 0) m_flashT = m_t; } else m_flashT = -1;
        round().update(m_state, m_t);
        if (m_advance && round().endingDone()) {
            m_advance = false;  // 끝 연출이 끝났다. 다음 라운드는 장면이 showRound()로 알려 준다
            m_ended = true;
        }
    }
}
void StageArtView::showRound(int slot) {
    if (slot < 0 || slot >= static_cast<int>(m_rounds.size()) || slot == m_round) return;
    m_round = slot;
    m_visual = 0;
    m_advance = false;
    m_ended = false;
    round().reset();
}
void StageArtView::onEvent(const GameEvent& event) {
    if (event.type == GameEvent::Type::LinesCleared) {
        // 줄 삭제 이벤트는 PhotoProgress가 줄을 세기 전에 온다. 이번 조각에 이미 지운 줄 + 이번에 지울 줄이 진행이다
        const int perPiece = config::kLinesPerPiece;
        const int lines = min(perPiece, perPiece - m_session.progress().linesUntilNextPiece() + event.value);
        // 실제 줄 수를 그림 진행 칸 수(goal)로 비율 환산한다. 예: 3줄로 끝나는 라운드도 그림은 10칸 진행
        int goal = round().goal(), visual = min(goal, (lines * goal + perPiece - 1) / perPiece);
        if (visual <= m_visual) return;
        vector<int> rows;
        for (int i = 0; i < visual - m_visual; ++i) rows.push_back(min(PlayStateReader::kRows - 1, event.row + i % max(1, event.value)));
        m_visual = visual;
        round().onLinesCleared(rows, m_visual, m_t);
    } else if (event.type == GameEvent::Type::BossTriggered) {
        round().onBossTriggered(m_t);
    } else if (event.type == GameEvent::Type::PieceFilled) {
        m_advance = true;  // 끝 연출이 끝나면 update()에서 다음 라운드로 넘긴다
    }
}
bool StageArtView::wantsPause() const { return !m_ended && (m_advance || !round().playing(m_t)); }
void StageArtView::render() const {
    resetPalette();
    fill(m_frame.px.begin(), m_frame.px.end(), 0);
    int k = m_flashT < 0 ? -1 : min(2, m_t - m_flashT);
    round().draw(m_frame, m_state, m_visual, m_t, k);
}
void StageArtView::draw(Console& console) const {
    if (m_drawnT != m_t) {
        m_drawnT = m_t;
        render();
        m_sixel = m_encoder.encode(m_frame, kScale);
        console.drawImage(m_origin, m_sixel);
    }
}
