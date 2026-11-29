#include "ui/Console.h"
#include <algorithm>
using namespace std;

Console::Console(ITerminal& terminal, int width, int height)
    : m_terminal(terminal), m_width(width), m_height(height),
      m_back(static_cast<size_t>(width * height)), m_front(m_back.size()) {
    m_terminal.open(width, height);
}

Console::~Console() {
    m_terminal.close();
}

void Console::clear() {
    fill(m_back.begin(), m_back.end(), Glyph{});
}

bool Console::isRowChanged(int y) const {
    const auto begin = m_back.begin() + static_cast<ptrdiff_t>(y * m_width);
    return !equal(begin, begin + m_width, m_front.begin() + static_cast<ptrdiff_t>(y * m_width));
}

void Console::drawImage(Point pos, const string& sixel) {
    m_images.emplace_back(pos, sixel);
}

void Console::present() {
    for (int y = 0; y < m_height; ++y) {
        if (m_forceRedraw || isRowChanged(y)) {
            writeRow(y);
        }
    }
    for (const auto& image : m_images) {
        m_terminal.writeRaw(image.first, image.second);
    }
    m_images.clear();
    m_terminal.flush();
    m_front = m_back;
    m_forceRedraw = false;
}

void Console::writeRow(int y) {
    // 마지막 줄의 마지막 칸에 쓰면 화면이 한 줄 밀리므로 비워 둔다.
    const int limit = (y == m_height - 1) ? m_width - 1 : m_width;
    int x = 0;
    while (x < limit) {
        const Glyph first = glyphAt(x, y);
        u32string run;
        int runEnd = x;
        while (runEnd < limit) {
            const Glyph& g = glyphAt(runEnd, y);
            if (g.fg != first.fg || g.bg != first.bg) {
                break;
            }
            run.push_back(g.ch);
            ++runEnd;
        }
        m_terminal.write({x, y}, run, first.fg, first.bg);
        x = runEnd;
    }
}

void Console::clearScreen() {
    m_terminal.clearScreen();
    m_forceRedraw = true;
}
