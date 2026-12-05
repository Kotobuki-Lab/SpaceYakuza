#pragma once

#include <array>

namespace ShooterStages::Stage1 {

/** @brief ステージ1を横切る破壊可能な隕石 */
struct Meteor {
    float travel = 0.0f;
    float scale = 1.0f;
    float yaw = 0.0f;
    float spin = 0.0f;
    float pathPhase = 0.0f;
    int hp = 0;
    bool destroyed = true;
    float tutorialY = 0.0f;
    bool straightPath = false;
    float speedScale = 1.0f;
    float driftY = 0.0f;
    float offsetY = 0.0f;
};

/** @brief 通常出現に予約する親隕石の数 */
inline constexpr int MeteorCount = 6;

/** @brief ステージ1固有の永続状態 */
struct State {
    // 親6個の同時破壊と、破片の最長寿命705フレーム中に追加される最大12個の親を収容する
    std::array<Meteor, MeteorCount + 2 * (MeteorCount + 12)> meteors {};
    int nextMeteorIndex = 0;
    int spawnFrames = 0;
};

}
