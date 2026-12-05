#pragma once

// 自動生成ファイル: 直接編集せず Stage2EnemySheetEasy.json を Tools/StageEditor.html で編集すること

#include "../Common/StageDefinition.h"

/**
 * @brief EASY用のStage2敵出現シート
 *
 * Ruleは { 敵構成種別, フラグ, スクリプト番号, 出現回数, 開始フレーム, 出現間隔,
 * 2D出現X(1/40), レール出現X(1/100), 出現Y(1/64), レール出現Z } の順で指定する
 */
namespace SpawnSheet {
    inline constexpr Rule Stage2EasyRules[] = {
        // チャプター1: 骨の門の前で上下の挟撃が交差。二股の扇が止まり、自機を狙い直す
        {11, 0, 62, 12, 38, 11, 104, -47, 56, 60}, // UTurn
        {11, MirrorY, 13, 12, 46, 11, 104, 47, -56, 60}, // PincerEasy
        {11, 0, 56, 14, 320, 8, 104, -47, 47, 60}, // SandFork
        {11, 0, 61, 7, 326, 8, 104, 47, -47, 60}, // Split
        {11, MirrorY, 61, 7, 326, 8, 119, 47, -47, 62}, // Split
        {3, 0, 0, 0, 520, 0, 104, 0, 0, 54}, // StraightShooterEnemy
        {11, MirrorY, 56, 17, 668, 8, 104, 47, -36, 60}, // SandFork
        {11, 0, 13, 9, 923, 10, 104, -47, 63, 60}, // PincerEasy
        {11, MirrorY, 13, 9, 930, 10, 104, 47, -63, 60}, // PincerEasy
        {11, 0, 15, 0, 950, 0, 104, -30, 51, 60}, // SweeperEasy
        // チャプター2: 固定輪の後を加速輪が追い、掃射の合間に二股の扇が左右から開く
        {11, 0, 14, 0, 60, 0, 104, -50, 29, 60}, // RingDropEasy
        {11, MirrorY, 14, 0, 60, 0, 104, 50, -29, 60}, // RingDropEasy
        {11, 0, 62, 17, 157, 11, 104, -47, 35, 60}, // UTurn
        {11, 0, 15, 5, 380, 27, 104, -40, 51, 60}, // SweeperEasy
        {11, MirrorY, 13, 11, 572, 11, 104, 47, -54, 60}, // PincerEasy
        {11, MirrorY, 15, 4, 600, 34, 104, 40, -51, 60}, // SweeperEasy
        {6, 0, 0, 0, 760, 0, 104, 0, 0, 54}, // SquareShooterEnemy
        {11, 0, 61, 6, 882, 12, 104, -47, 59, 60}, // Split
        {11, MirrorY, 61, 5, 882, 12, 123, -47, 59, 63}, // Split
        {11, MirrorY, 56, 11, 891, 12, 104, 47, -59, 60}, // SandFork
        {11, 0, 14, 0, 950, 0, 104, 0, 0, 60}, // RingDropEasy
        // チャプター3: 四角い輪のトンネルを抜ける間に、護衛が二股の遅延弾を広げる
        {11, 0, 16, 0, 40, 0, 104, 0, 0, 60}, // SquareCoreEasy
        {11, 0, 62, 9, 162, 11, 104, -47, 54, 60}, // UTurn
        {11, MirrorY, 13, 9, 170, 11, 104, 47, -54, 60}, // PincerEasy
        {11, 0, 61, 8, 512, 11, 104, -47, 47, 60}, // Split
        {11, MirrorY, 61, 8, 512, 11, 122, -47, 47, 63}, // Split
        {11, 0, 56, 9, 868, 11, 104, -47, 44, 60}, // SandFork
        {11, MirrorY, 56, 9, 876, 11, 104, 47, -44, 60}, // SandFork
    };
    inline constexpr std::uint8_t Stage2EasyChapterFirstRule[] = {0, 10, 21, 28};
    inline constexpr Sheet Stage2Easy {Stage2EasyRules, Stage2EasyChapterFirstRule, 1200, 3};
}
