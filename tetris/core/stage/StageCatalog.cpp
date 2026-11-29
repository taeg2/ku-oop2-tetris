#include "stage/StageCatalog.h"
#include <memory>
#include "common/ConfigException.h"
#include "boss/BlackoutGimmick.h"
#include "boss/ForgetGimmick.h"
#include "common/GameConfig.h"
#include "boss/ShapeShiftGimmick.h"
using namespace std;

StageCatalog::StageCatalog() {
    // STAGE 1 어린 시절: 보스 "짙은 안개" - 보드 일부를 가린다
    m_stages.push_back(StageConfig{
        config::kStage1DropMs,
        [] {
            return Boss(make_unique<BlackoutGimmick>(config::kBlackoutIntervalMs, config::kBlackoutDurationMs,
                                                     config::kBlackoutWidth, config::kBlackoutHeight));
        }});
    // STAGE 2 진학과 취업: 보스 "엉킨 실타래" - 떨어지는 블록 모양이 바뀐다
    m_stages.push_back(StageConfig{
        config::kStage2DropMs,
        [] {
            return Boss(make_unique<ShapeShiftGimmick>(config::kShapeShiftIntervalMs, config::kShapeShiftWarningMs));
        }});
    // STAGE 3 결혼과 출산: 보스 "지우개" - 쌓인 칸을 깜빡이게 한 뒤 지운다
    m_stages.push_back(StageConfig{
        config::kStage3DropMs,
        [] {
            return Boss(make_unique<ForgetGimmick>(config::kForgetIntervalMs, config::kForgetWarningMs,
                                                   config::kForgetCellCount));
        }});
}

const StageConfig& StageCatalog::get(int index) const {
    if (index < 0 || index >= count()) {
        throw ConfigException("스테이지 번호 " + to_string(index) + " 가 범위를 벗어났습니다");
    }
    return m_stages[static_cast<size_t>(index)];
}
