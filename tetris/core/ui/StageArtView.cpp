#include "ui/StageArtView.h"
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

StageArtView::StageArtView(Point origin, const StageSession& session, int linesPerRound) : View(origin), m_state(session), m_linesPerRound(linesPerRound) {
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
        int lines = linesInRound();
        if (lines != m_seenLines) { m_seenLines = lines; applyProgress(lines); }
        round().update(m_state, m_t);
        if (m_advance && round().endingDone()) {
            m_advance = false;
            m_visual = 0;  // 남은 줄은 PhotoProgress가 들고 있고, 다음 줄 삭제 때 새 라운드 그림에 반영된다
            m_seenLines = linesInRound();
            if (m_round + 1 < static_cast<int>(m_rounds.size())) ++m_round;
            round().reset();
        }
    }
}
void StageArtView::onEvent(const GameEvent& event) {
    if (event.type == GameEvent::Type::LinesCleared) {
        // PhotoProgress는 줄 삭제 연출이 끝난 뒤에 줄을 더한다. 그림은 update()에서 진행이 바뀐 것을 보고 따라간다
        m_clearRow = event.row; m_clearCount = max(1, event.value);
    } else if (event.type == GameEvent::Type::PieceFilled) {
        m_advance = true;  // 끝 연출이 끝나면 update()에서 다음 라운드로 넘긴다
    }
}
int StageArtView::linesInRound() const {
    if (m_advance) return m_linesPerRound;      // 이 라운드의 사진 조각은 이미 채워졌다
    if (m_state.photoComplete()) return 0;      // 사진이 다 찼고 다음 스테이지는 아직 시작 전
    return max(0, m_linesPerRound - m_state.linesToNextPiece());
}
void StageArtView::applyProgress(int lines) {
    // 실제 줄 수를 그림 진행 칸 수(goal)로 비율 환산한다. 예: 3줄로 끝나는 라운드도 그림은 10칸 진행
    int goal = round().goal(), visual = min(goal, (lines * goal + m_linesPerRound - 1) / m_linesPerRound);
    if (visual <= m_visual) return;
    vector<int> rows;
    for (int i = 0; i < visual - m_visual; ++i) rows.push_back(min(PlayStateReader::kRows - 1, m_clearRow + i % m_clearCount));
    m_visual = visual;
    round().onLinesCleared(rows, m_visual, m_t);
}
bool StageArtView::wantsPause() const { return m_advance || !round().playing(m_t); }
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
