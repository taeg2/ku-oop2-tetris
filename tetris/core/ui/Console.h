#pragma once
#include <string>
#include <vector>
#include "common/Color.h"
#include "common/Point.h"
#include "ui/ITerminal.h"
using namespace std;

// 화면 한 칸 (문자 + 글자색 + 배경색)
class Glyph {
public:
    char32_t ch = U' ';
    Color fg = Color::Gray;
    Color bg = Color::Black;

    bool operator==(const Glyph& rhs) const {
        return ch == rhs.ch && fg == rhs.fg && bg == rhs.bg;
    }
};

// 화면 버퍼. 그림(Sixel)은 drawImage()로 모았다가 present()에서 한꺼번에 내보내고,
// 글자 버퍼는 바뀐 줄만 ITerminal로 내보내 화면을 지운다. 운영체제별 출력 방법은 ITerminal 구현이 맡는다.
class Console {
public:
    Console(ITerminal& terminal, int width, int height);
    ~Console();
    Console(const Console&) = delete;
    Console& operator=(const Console&) = delete;

    void drawImage(Point pos, const string& sixel);  // Sixel 이미지를 pos 칸에 그린다. 글자 버퍼와 따로 present()에서 출력된다

    void clear();
    void present();      // 바뀐 줄만 터미널에 반영
    void clearScreen();  // 터미널 화면 전체 지우기

    int width() const { return m_width; }
    int height() const { return m_height; }

private:
    Glyph& glyphAt(int x, int y) { return m_back[static_cast<size_t>(y * m_width + x)]; }
    bool isRowChanged(int y) const;
    void writeRow(int y);

    ITerminal& m_terminal;
    int m_width;
    int m_height;
    vector<Glyph> m_back;
    vector<Glyph> m_front;
    bool m_forceRedraw = true;
    vector<pair<Point, string>> m_images;
};
