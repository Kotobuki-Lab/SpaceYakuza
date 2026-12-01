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
        // チャプター1: 妖精の列: 1体ずつ撃つ自機狙い弾を、横に動いてかわす
        {11, 0, 0, 4, 40, 14, 104, -50, 45, 60}, // ArcEasy
        {11, MirrorY, 0, 4, 200, 14, 104, 50, -45, 60}, // ArcEasy
        {11, 0, 0, 4, 360, 14, 104, -30, 45, 60}, // ArcEasy
        {11, 0, 0, 4, 640, 10, 104, -60, 45, 60}, // ArcEasy
        {11, MirrorY, 0, 4, 780, 10, 104, 60, -45, 60}, // ArcEasy
        // チャプター2: 止まって扇: 自機を中心にした奇数弾を、少しずれてかわす
        {11, 0, 3, 0, 40, 0, 104, -60, 32, 60}, // StopFanEasy
        {11, 0, 3, 0, 100, 0, 104, 0, 0, 60}, // StopFanEasy
        {11, 0, 0, 4, 300, 14, 104, -40, 45, 60}, // ArcEasy
        {11, MirrorY, 0, 4, 480, 14, 104, 40, -45, 60}, // ArcEasy
        {11, 0, 3, 0, 640, 0, 104, -40, 38, 60}, // StopFanEasy
        {11, MirrorY, 3, 0, 640, 0, 104, 40, -38, 60}, // StopFanEasy
        {11, 0, 3, 0, 760, 0, 104, 0, 0, 60}, // StopFanEasy
        // チャプター3: 中型機: 回転弾、自機狙いの扇、逆回転の回転弾
        {11, 0, 9, 0, 40, 0, 104, 0, 0, 60}, // TurretEasy
        {11, 0, 0, 3, 300, 16, 104, -60, 48, 60}, // ArcEasy
        {11, MirrorY, 0, 3, 450, 16, 104, 60, -48, 60}, // ArcEasy
        {11, 0, 0, 3, 600, 16, 104, -60, 48, 60}, // ArcEasy
        {3, 0, 0, 0, 800, 0, 104, 30, 38, 60}, // StraightShooterEnemy
    };
    inline constexpr std::uint8_t Stage1EasyChapterFirstRule[] = {0, 5, 12, 17};
    inline constexpr Sheet Stage1Easy {Stage1EasyRules, Stage1EasyChapterFirstRule, 1000, 3};
}
