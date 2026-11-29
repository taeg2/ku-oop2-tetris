#pragma once
#include "common/ISoundPlayer.h"

// 아무 소리도 내지 않는 사운드 (실행 인자 --mute, Mac/Linux)
class MuteSoundPlayer : public ISoundPlayer {
public:
    void play(SoundId id) override;
};
