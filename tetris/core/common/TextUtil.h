#pragma once
#include <string>
using namespace std;

// 문자열 도우미. 터미널에 보낼 글자(UTF-32)를 UTF-8 바이트로 바꾼다.
class TextUtil {
public:
    static string encode(const u32string& text);
};
