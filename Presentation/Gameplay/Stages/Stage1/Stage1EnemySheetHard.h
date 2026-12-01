#pragma once

// 自動生成ファイル: 直接編集せず Stage1EnemySheetHard.json を Tools/StageEditor.html で編集すること

#include "../Common/StageDefinition.h"

/**
 * @brief HARD用のStage1敵出現シート
 *
 * Ruleは { 敵構成種別, フラグ, スクリプト番号, 出現回数, 開始フレーム, 出現間隔,
 * 2D出現X(1/40), レール出現X(1/100), 出現Y(1/64), レール出現Z } の順で指定する
 */
namespace SpawnSheet {
    inline constexpr Rule Stage1HardRules[] = {
        // チャプター1: 妖精の列: 1体ずつ撃つ自機狙い弾を、横に動いてかわす
        {11, 0, 2, 5, 40, 14, 104, -50, 45, 60}, // ArcHard
        {11, MirrorY, 2, 5, 200, 14, 104, 50, -45, 60}, // ArcHard
        {11, 0, 2, 5, 360, 14, 104, -30, 45, 60}, // ArcHard
        {11, MirrorY, 2, 5, 380, 14, 104, 30, -45, 60}, // ArcHard
        {3, 0, 0, 0, 560, 0, 104, 0, 0, 60}, // StraightShooterEnemy
        {11, 0, 2, 6, 640, 10, 104, -60, 45, 60}, // ArcHard
        {11, MirrorY, 2, 6, 780, 10, 104, 60, -45, 60}, // ArcHard
        // チャプター2: 止まって扇: 自機を中心にした奇数弾を、少しずれてかわす
        {11, 0, 5, 0, 40, 0, 104, -60, 32, 60}, // StopFanHard
        {11, MirrorY, 5, 0, 70, 0, 104, 60, -32, 60}, // StopFanHard
        {11, 0, 5, 0, 100, 0, 104, 0, 0, 60}, // StopFanHard
        {11, 0, 2, 4, 300, 14, 104, -40, 45, 60}, // ArcHard
        {1, 0, 0, 0, 420, 0, 104, 0, 0, 60}, // HeavyEnemy
        {11, MirrorY, 2, 4, 480, 14, 104, 40, -45, 60}, // ArcHard
        {11, 0, 5, 0, 640, 0, 104, -40, 38, 60}, // StopFanHard
        {11, MirrorY, 5, 0, 640, 0, 104, 40, -38, 60}, // StopFanHard
        {11, 0, 5, 0, 760, 0, 104, 0, 0, 60}, // StopFanHard
        // チャプター3: うねる列と砲台: 列の波と全周弾の隙間を探す
        {11, 0, 8, 5, 30, 22, 104, -40, 22, 60}, // WaveHard
        {5, 0, 0, 0, 200, 0, 104, 60, -32, 60}, // CircleShooterEnemy
        {11, MirrorY, 8, 5, 330, 22, 104, 40, -22, 60}, // WaveHard
        {5, 0, 0, 0, 480, 0, 104, -60, 32, 60}, // CircleShooterEnemy
        {11, 0, 5, 0, 650, 0, 104, 0, 0, 60}, // StopFanHard
        {11, 0, 8, 3, 700, 20, 104, -50, 22, 60}, // WaveHard
        {11, MirrorY, 8, 3, 710, 20, 104, 50, -22, 60}, // WaveHard
        // チャプター4: 中型機: 回転弾、自機狙いの扇、逆回転の回転弾
        {11, 0, 11, 0, 40, 0, 104, 0, 0, 60}, // TurretHard
        {11, 0, 2, 3, 300, 16, 104, -60, 48, 60}, // ArcHard
        {11, MirrorY, 2, 3, 450, 16, 104, 60, -48, 60}, // ArcHard
        {11, 0, 2, 3, 600, 16, 104, -60, 48, 60}, // ArcHard
        {3, 0, 0, 0, 800, 0, 104, 30, 38, 60}, // StraightShooterEnemy
        // チャプター5: 上下2機の中型機: 互いに逆回りの回転弾の中を抜ける
        {11, 0, 12, 0, 40, 0, 104, -50, 32, 60}, // TwinTurretHard
        {11, MirrorY, 12, 0, 40, 0, 104, 50, -32, 60}, // TwinTurretHard
        {11, 0, 2, 4, 520, 14, 104, -70, 51, 60}, // ArcHard
        {11, MirrorY, 2, 4, 700, 14, 104, 70, -51, 60}, // ArcHard
    };
    inline constexpr std::uint8_t Stage1HardChapterFirstRule[] = {0, 7, 16, 23, 28, 32};
    inline constexpr Sheet Stage1Hard {Stage1HardRules, Stage1HardChapterFirstRule, 1000, 5};
}
