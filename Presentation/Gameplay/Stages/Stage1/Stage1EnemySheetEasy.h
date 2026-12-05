#pragma once

// 自動生成ファイル: 直接編集せず Stage1EnemySheetEasy.json を Tools/StageEditor.html で編集すること

#include "../Common/StageDefinition.h"

/**
 * @brief EASY用のStage1敵出現シート
 *
 * Ruleは { 敵構成種別, フラグ, スクリプト番号, 出現回数, 開始フレーム, 出現間隔,
 * 2D出現X(1/40), レール出現X(1/100), 出現Y(1/64), レール出現Z } の順で指定する
 */
namespace SpawnSheet {
    inline constexpr Rule Stage1EasyRules[] = {
        // チャプター1: 彗星列と反転アーク。加速する狙撃をかわし、最後は中央先行のV字編隊を抜ける
        {11, 0, 60, 18, 36, 8, 104, -47, 42, 60}, // Circle
        {11, MirrorY, 0, 17, 275, 8, 104, 47, -45, 60}, // ArcEasy
        {11, 0, 55, 12, 510, 9, 104, -47, 50, 60}, // Comet
        {11, 0, 61, 5, 517, 10, 104, 47, -50, 60}, // Split
        {11, MirrorY, 61, 5, 517, 10, 121, 47, -50, 62}, // Split
        {11, 0, 55, 9, 766, 8, 104, 0, 0, 60}, // Comet
        {11, 0, 0, 9, 786, 8, 104, -47, 55, 60}, // ArcEasy
        {11, MirrorY, 0, 9, 792, 8, 104, 47, -55, 60}, // ArcEasy
        // チャプター2: 停止砲の減速扇が一度止まって再照準。上下の護衛が左右から揺れながら迫る
        {11, 0, 3, 0, 40, 0, 104, -60, 32, 60}, // StopFanEasy
        {11, 0, 3, 0, 100, 0, 104, 0, 0, 60}, // StopFanEasy
        {11, 0, 60, 11, 140, 11, 104, -47, 47, 60}, // Circle
        {11, MirrorY, 0, 11, 149, 11, 104, 47, -47, 60}, // ArcEasy
        {11, 0, 61, 7, 382, 10, 104, 47, -31, 60}, // Split
        {11, MirrorY, 61, 6, 382, 10, 121, 47, -31, 62}, // Split
        {11, 0, 3, 0, 640, 0, 104, -40, 38, 60}, // StopFanEasy
        {11, MirrorY, 3, 0, 640, 0, 104, 40, -38, 60}, // StopFanEasy
        {11, 0, 55, 10, 660, 12, 104, -47, 58, 60}, // Comet
        {11, MirrorY, 55, 9, 670, 13, 104, 47, -58, 60}, // Comet
        {11, 0, 3, 0, 760, 0, 104, 0, 0, 60}, // StopFanEasy
        // チャプター3: 回転砲の輪を抜けながら左右交互の彗星護衛を狙う
        {11, 0, 9, 0, 40, 0, 104, 0, 0, 60}, // TurretEasy
        {11, 0, 60, 8, 155, 11, 104, -47, 54, 60}, // Circle
        {11, MirrorY, 55, 7, 164, 13, 104, 47, -54, 60}, // Comet
        {11, 0, 61, 6, 445, 11, 104, 47, -38, 60}, // Split
        {11, MirrorY, 61, 6, 445, 11, 122, 47, -38, 63}, // Split
        {11, 0, 55, 14, 711, 10, 104, -47, 32, 60}, // Comet
        {3, 0, 0, 0, 800, 0, 104, 30, 38, 60}, // StraightShooterEnemy
    };
    inline constexpr std::uint8_t Stage1EasyChapterFirstRule[] = {0, 8, 19, 26};
    inline constexpr Sheet Stage1Easy {Stage1EasyRules, Stage1EasyChapterFirstRule, 1000, 3};
}
