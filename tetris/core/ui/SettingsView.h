#pragma once
#include <string>
#include <vector>
#include "common/Command.h"
#include "ui/PixelArt.h"
#include "ui/SixelEncoder.h"
#include "ui/View.h"
using namespace std;

// 설정 화면. 소리 켜기/끄기와 조작 키 목록을 보여 준다. 소리 값은 soundOn()으로 읽어 가서 바꿔 끼운다
class SettingsView : public View {
public:
    inline static const int kScale = 2;
    inline static const int kFrameMs = 100;
    explicit SettingsView(Point origin);
    void open(bool soundOn, const Frame& background);  // 뒤에 깔 화면을 그린 바로 뒤에 부른다
    void handle(Command command);
    void update(int dtMs) override;
    void draw(Console& console) const override;
    bool isOpen() const { return m_open; }
    bool soundOn() const { return m_sound; }
    const Frame& frame() const { return m_frame; }
private:
    void render() const;
    bool m_open = false, m_sound = true;
    int m_t = 0, m_accMs = 0, m_flipT = -100;
    vector<RGB> m_background;
    mutable Frame m_frame;
    mutable int m_drawnT = -1;
    mutable string m_sixel;
    SixelEncoder m_encoder;
};
