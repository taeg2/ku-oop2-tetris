#pragma once
#include "common/Point.h"
#include "ui/Console.h"

// 그림 화면(집, 앨범, 라운드, 메뉴, 엔딩 등)의 추상 클래스. 장면이 update()/draw()를 부른다.
//     View는 게임 상태를 const로 읽기만 하고 바꾸지 않는다.
class View {
public:
    explicit View(Point origin);
    virtual ~View() = default;

    virtual void update(int dtMs);  // 기본은 아무것도 하지 않는다
    virtual void draw(Console& console) const = 0;

protected:
    Point m_origin;
};
