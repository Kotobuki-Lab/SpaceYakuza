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
        // チャプター1: 彗星列と反転アーク。加速する狙撃をかわし、最後は中央先行のV字編隊を抜ける
        {11, 0, 60, 23, 36, 6, 104, -47, 42, 60}, // Circle
        {11, MirrorY, 1, 21, 275, 7, 104, 47, -45, 60}, // ArcNormal
        {11, 0, 55, 15, 510, 7, 104, -47, 50, 60}, // Comet
        {11, 0, 61, 8, 517, 7, 104, 47, -50, 60}, // Split
        {11, MirrorY, 61, 7, 517, 7, 118, 47, -50, 62}, // Split
        {3, 0, 0, 0, 560, 0, 104, 0, 0, 60}, // StraightShooterEnemy
        {11, 0, 55, 9, 766, 6, 104, 0, 0, 60}, // Comet
        {11, 0, 1, 17, 786, 6, 104, -47, 55, 60}, // ArcNormal
        {11, MirrorY, 1, 16, 792, 6, 104, 47, -55, 60}, // ArcNormal
        // チャプター2: 停止砲の減速扇が一度止まって再照準。上下の護衛が左右から揺れながら迫る
        {11, 0, 4, 0, 40, 0, 104, -60, 32, 60}, // StopFanNormal
        {11, MirrorY, 4, 0, 70, 0, 104, 60, -32, 60}, // StopFanNormal
        {11, 0, 4, 0, 100, 0, 104, 0, 0, 60}, // StopFanNormal
        {11, 0, 60, 13, 140, 9, 104, -47, 47, 60}, // Circle
        {11, MirrorY, 1, 13, 149, 9, 104, 47, -47, 60}, // ArcNormal
        {11, 0, 61, 10, 382, 9, 104, 47, -31, 60}, // Split
        {11, MirrorY, 61, 9, 382, 9, 120, 47, -31, 62}, // Split
        {1, 0, 0, 0, 420, 0, 104, 0, 0, 60}, // HeavyEnemy
        {11, 0, 4, 0, 640, 0, 104, -40, 38, 60}, // StopFanNormal
        {11, MirrorY, 4, 0, 640, 0, 104, 40, -38, 60}, // StopFanNormal
        {11, 0, 55, 13, 660, 10, 104, -47, 58, 60}, // Comet
        {11, MirrorY, 55, 12, 670, 11, 104, 47, -58, 60}, // Comet
        {11, 0, 4, 0, 760, 0, 104, 0, 0, 60}, // StopFanNormal
        // チャプター3: 波形列の間から彗星が斜行。奥行きでは横揺れの照準線を横切る
        {11, 0, 60, 14, 36, 13, 104, -47, 28, 60}, // Circle
        {5, 0, 0, 0, 200, 0, 104, 60, -32, 60}, // CircleShooterEnemy
        {11, MirrorY, 55, 21, 310, 9, 104, 47, -38, 60}, // Comet
        {5, 0, 0, 0, 480, 0, 104, -60, 32, 60}, // CircleShooterEnemy
        {11, 0, 7, 8, 540, 14, 104, -47, 38, 60}, // WaveNormal
        {11, 0, 61, 4, 551, 16, 104, 47, -38, 60}, // Split
        {11, MirrorY, 61, 3, 551, 16, 126, 47, -38, 64}, // Split
        {11, 0, 4, 0, 650, 0, 104, 0, 0, 60}, // StopFanNormal
        {11, 0, 55, 14, 805, 10, 104, -47, 48, 60}, // Comet
        {11, MirrorY, 55, 14, 812, 10, 104, 47, -48, 60}, // Comet
        // チャプター4: 回転砲の輪を抜けながら左右交互の彗星護衛を狙う
        {11, 0, 10, 0, 40, 0, 104, 0, 0, 60}, // TurretNormal
        {11, 0, 60, 9, 155, 10, 104, -47, 54, 60}, // Circle
        {11, MirrorY, 55, 9, 164, 10, 104, 47, -54, 60}, // Comet
        {11, 0, 61, 9, 445, 9, 104, 47, -38, 60}, // Split
        {11, MirrorY, 61, 8, 445, 9, 120, 47, -38, 62}, // Split
        {11, 0, 55, 20, 711, 8, 104, -47, 32, 60}, // Comet
        {3, 0, 0, 0, 800, 0, 104, 30, 38, 60}, // StraightShooterEnemy
    };
    inline constexpr std::uint8_t Stage1NormalChapterFirstRule[] = {0, 9, 22, 32, 39};
    inline constexpr Sheet Stage1Normal {Stage1NormalRules, Stage1NormalChapterFirstRule, 1000, 4};
}
