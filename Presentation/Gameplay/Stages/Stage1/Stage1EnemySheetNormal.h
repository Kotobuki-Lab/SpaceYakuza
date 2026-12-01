#pragma once

// 自動生成ファイル: 直接編集せず Stage1EnemySheetNormal.json を Tools/StageEditor.html で編集すること

#include "../Common/StageDefinition.h"

/**
 * @brief NORMAL用のStage1敵出現シート
 *
 * Ruleは { 敵構成種別, フラグ, スクリプト番号, 出現回数, 開始フレーム, 出現間隔,
 * 2D出現X(1/40), レール出現X(1/100), 出現Y(1/64), レール出現Z } の順で指定する
 */
namespace SpawnSheet {
    inline constexpr Rule Stage1NormalRules[] = {
        // チャプター1: 妖精の列: 1体ずつ撃つ自機狙い弾を、横に動いてかわす
        {11, 0, 1, 5, 40, 14, 104, -50, 45, 60}, // ArcNormal
        {11, MirrorY, 1, 5, 200, 14, 104, 50, -45, 60}, // ArcNormal
        {11, 0, 1, 5, 360, 14, 104, -30, 45, 60}, // ArcNormal
        {11, MirrorY, 1, 5, 380, 14, 104, 30, -45, 60}, // ArcNormal
        {3, 0, 0, 0, 560, 0, 104, 0, 0, 60}, // StraightShooterEnemy
        {11, 0, 1, 6, 640, 10, 104, -60, 45, 60}, // ArcNormal
        {11, MirrorY, 1, 6, 780, 10, 104, 60, -45, 60}, // ArcNormal
        // チャプター2: 止まって扇: 自機を中心にした奇数弾を、少しずれてかわす
        {11, 0, 4, 0, 40, 0, 104, -60, 32, 60}, // StopFanNormal
        {11, MirrorY, 4, 0, 70, 0, 104, 60, -32, 60}, // StopFanNormal
        {11, 0, 4, 0, 100, 0, 104, 0, 0, 60}, // StopFanNormal
        {11, 0, 1, 4, 300, 14, 104, -40, 45, 60}, // ArcNormal
        {1, 0, 0, 0, 420, 0, 104, 0, 0, 60}, // HeavyEnemy
        {11, MirrorY, 1, 4, 480, 14, 104, 40, -45, 60}, // ArcNormal
        {11, 0, 4, 0, 640, 0, 104, -40, 38, 60}, // StopFanNormal
        {11, MirrorY, 4, 0, 640, 0, 104, 40, -38, 60}, // StopFanNormal
        {11, 0, 4, 0, 760, 0, 104, 0, 0, 60}, // StopFanNormal
        // チャプター3: うねる列と砲台: 列の波と全周弾の隙間を探す
        {11, 0, 7, 5, 30, 22, 104, -40, 22, 60}, // WaveNormal
        {5, 0, 0, 0, 200, 0, 104, 60, -32, 60}, // CircleShooterEnemy
        {11, MirrorY, 7, 5, 330, 22, 104, 40, -22, 60}, // WaveNormal
        {5, 0, 0, 0, 480, 0, 104, -60, 32, 60}, // CircleShooterEnemy
        {11, 0, 4, 0, 650, 0, 104, 0, 0, 60}, // StopFanNormal
        {11, 0, 7, 3, 700, 20, 104, -50, 22, 60}, // WaveNormal
        {11, MirrorY, 7, 3, 710, 20, 104, 50, -22, 60}, // WaveNormal
        // チャプター4: 中型機: 回転弾、自機狙いの扇、逆回転の回転弾
        {11, 0, 10, 0, 40, 0, 104, 0, 0, 60}, // TurretNormal
        {11, 0, 1, 3, 300, 16, 104, -60, 48, 60}, // ArcNormal
        {11, MirrorY, 1, 3, 450, 16, 104, 60, -48, 60}, // ArcNormal
        {11, 0, 1, 3, 600, 16, 104, -60, 48, 60}, // ArcNormal
        {3, 0, 0, 0, 800, 0, 104, 30, 38, 60}, // StraightShooterEnemy
    };
    inline constexpr std::uint8_t Stage1NormalChapterFirstRule[] = {0, 7, 16, 23, 28};
    inline constexpr Sheet Stage1Normal {Stage1NormalRules, Stage1NormalChapterFirstRule, 1000, 4};
}
