#pragma once

// 自動生成ファイル: 直接編集せず Stage2EnemySheetHard.json を Tools/StageEditor.html で編集すること

#include "../Common/StageDefinition.h"

/**
 * @brief HARD用のStage2敵出現シート
 *
 * Ruleは { 敵構成種別, フラグ, スクリプト番号, 出現回数, 開始フレーム, 出現間隔,
 * 2D出現X(1/40), レール出現X(1/100), 出現Y(1/64), レール出現Z } の順で指定する
 */
namespace SpawnSheet {
    inline constexpr Rule Stage2HardRules[] = {
        // チャプター1: 骨の門の前で上下の挟撃が交差。二股の扇が止まり、自機を狙い直す
        {11, 0, 62, 20, 38, 6, 104, -47, 56, 60}, // UTurn
        {11, MirrorY, 21, 19, 46, 6, 104, 47, -56, 60}, // PincerHard
        {11, 0, 56, 26, 320, 5, 104, -47, 47, 60}, // SandFork
        {11, 0, 61, 13, 326, 5, 104, 47, -47, 60}, // Split
        {11, MirrorY, 61, 13, 326, 5, 116, 47, -47, 61}, // Split
        {3, 0, 0, 0, 520, 0, 104, 0, 0, 54}, // StraightShooterEnemy
        {11, MirrorY, 56, 26, 668, 5, 104, 47, -36, 60}, // SandFork
        {11, 0, 21, 15, 923, 5, 104, -47, 63, 60}, // PincerHard
        {11, MirrorY, 21, 15, 930, 5, 104, 47, -63, 60}, // PincerHard
        {11, 0, 23, 0, 950, 0, 104, -30, 51, 60}, // SweeperHard
        // チャプター2: 固定輪の後を加速輪が追い、掃射の合間に二股の扇が左右から開く
        {11, 0, 22, 0, 60, 0, 104, -50, 29, 60}, // RingDropHard
        {11, MirrorY, 22, 0, 60, 0, 104, 50, -29, 60}, // RingDropHard
        {11, 0, 62, 26, 157, 9, 104, -47, 35, 60}, // UTurn
        {11, 0, 23, 5, 380, 27, 104, -40, 51, 60}, // SweeperHard
        {11, MirrorY, 21, 15, 572, 10, 104, 47, -54, 60}, // PincerHard
        {11, MirrorY, 23, 5, 600, 27, 104, 40, -51, 60}, // SweeperHard
        {6, 0, 0, 0, 760, 0, 104, 0, 0, 54}, // SquareShooterEnemy
        {11, 0, 61, 8, 882, 11, 104, -47, 59, 60}, // Split
        {11, MirrorY, 61, 7, 882, 11, 122, -47, 59, 63}, // Split
        {11, MirrorY, 56, 15, 891, 11, 104, 47, -59, 60}, // SandFork
        {11, 0, 22, 0, 950, 0, 104, 0, 0, 60}, // RingDropHard
        // チャプター3: 対の四角砲に続く三波。再照準の扇から上下の挟撃へ移る
        {6, 0, 0, 0, 100, 0, 104, -60, 38, 54}, // SquareShooterEnemy
        {6, 0, 0, 0, 100, 0, 104, 60, -38, 54}, // SquareShooterEnemy
        {11, 0, 62, 17, 212, 9, 104, -47, 61, 60}, // UTurn
        {11, MirrorY, 56, 15, 220, 9, 104, 47, -61, 60}, // SandFork
        {11, 0, 61, 13, 512, 8, 104, 47, -51, 60}, // Split
        {11, MirrorY, 61, 13, 512, 8, 119, 47, -51, 62}, // Split
        {11, 0, 21, 21, 815, 9, 104, -47, 49, 60}, // PincerHard
        {11, MirrorY, 21, 21, 822, 9, 104, 47, -49, 60}, // PincerHard
        {11, 0, 22, 0, 960, 0, 104, 0, 0, 60}, // RingDropHard
        // チャプター4: 四角い輪のトンネルを抜ける間に、護衛が二股の遅延弾を広げる
        {11, 0, 24, 0, 40, 0, 104, 0, 0, 60}, // SquareCoreHard
        {11, 0, 62, 14, 162, 9, 104, -47, 54, 60}, // UTurn
        {11, MirrorY, 21, 14, 170, 9, 104, 47, -54, 60}, // PincerHard
        {11, 0, 61, 12, 512, 10, 104, -47, 47, 60}, // Split
        {11, MirrorY, 61, 12, 512, 10, 121, -47, 47, 62}, // Split
        {11, 0, 56, 13, 868, 10, 104, -47, 44, 60}, // SandFork
        {11, MirrorY, 56, 13, 876, 10, 104, 47, -44, 60}, // SandFork
        // チャプター5: 上下の輪と掃射の間を、再照準弾を残す砂の隊列が縫う
        {11, 0, 22, 0, 40, 0, 104, -60, 32, 60}, // RingDropHard
        {11, MirrorY, 22, 0, 40, 0, 104, 60, -32, 60}, // RingDropHard
        {11, MirrorY, 62, 24, 151, 9, 104, 47, -42, 60}, // UTurn
        {11, 0, 23, 5, 300, 24, 104, -40, 54, 60}, // SweeperHard
        {11, MirrorY, 23, 5, 300, 24, 104, 40, -54, 60}, // SweeperHard
        {11, 0, 21, 18, 482, 9, 104, -47, 55, 60}, // PincerHard
        {11, 0, 61, 9, 490, 9, 104, 47, -55, 60}, // Split
        {11, MirrorY, 61, 8, 490, 9, 120, 47, -55, 62}, // Split
        {11, 0, 22, 0, 600, 0, 104, 0, 0, 60}, // RingDropHard
        {11, 0, 56, 23, 821, 8, 104, -47, 50, 60}, // SandFork
        {11, MirrorY, 56, 23, 828, 8, 104, 47, -50, 60}, // SandFork
        {11, 0, 22, 0, 950, 0, 104, -60, 32, 60}, // RingDropHard
        {11, MirrorY, 22, 0, 950, 0, 104, 60, -32, 60}, // RingDropHard
    };
    inline constexpr std::uint8_t Stage2HardChapterFirstRule[] = {0, 10, 21, 30, 37, 50};
    inline constexpr Sheet Stage2Hard {Stage2HardRules, Stage2HardChapterFirstRule, 1200, 5};
}
