#include "ui/PrologueView.h"
#include <algorithm>
#include <string>
#include "ui/PixelFont.h"
using namespace std;

PrologueView::PrologueView(Point origin) : View(origin) {}
void PrologueView::start(int stage) { m_house.start(stage, m_t); }
void PrologueView::handle(Command command) { m_house.handle(command, m_t); }
void PrologueView::update(int dtMs) {
    View::update(dtMs);
    m_accMs += dtMs;
    while (m_accMs >= kFrameMs) { m_accMs -= kFrameMs; ++m_t; m_house.update(m_t); }
}
void PrologueView::render() const {
    resetPalette();
    fill(m_frame.px.begin(), m_frame.px.end(), 0);
    m_house.draw(m_frame, m_t);
    if (m_house.active()) drawSkipButton();
}
void PrologueView::drawSkipButton() const {
    // 오른쪽 위 Skip 버튼. 메뉴 아래 힌트(MenuArt::hint)와 같은 어두운 상자에 밝은 글자
    const string label = "SKIP - ESC";
    int w = Font::width(label) + 14, x = Frame::W - w - 8, y = 8;
    m_frame.rect(x, y, w, 13, C(20, 14, 16));
    Font::draw(m_frame, label, x + 7, y + 3, C(230, 220, 200));
}
void PrologueView::draw(Console& console) const {
    if (m_drawnT == m_t) return;
    m_drawnT = m_t;
    render();
    m_sixel = m_encoder.encode(m_frame, kScale);
    console.drawImage(m_origin, m_sixel);
}
