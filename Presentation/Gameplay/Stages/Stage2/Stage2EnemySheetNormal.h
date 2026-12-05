#pragma once

// 自動生成ファイル: 直接編集せず Stage2EnemySheetNormal.json を Tools/StageEditor.html で編集すること

#include "../Common/StageDefinition.h"

/**
 * @brief NORMAL用のStage2敵出現シート
 *
 * Ruleは { 敵構成種別, フラグ, スクリプト番号, 出現回数, 開始フレーム, 出現間隔,
 * 2D出現X(1/40), レール出現X(1/100), 出現Y(1/64), レール出現Z } の順で指定する
 */
namespace SpawnSheet {
    inline constexpr Rule Stage2NormalRules[] = {
        // チャプター1: 骨の門の前で上下の挟撃が交差。二股の扇が止まり、自機を狙い直す
        {11, 0, 62, 15, 38, 7, 104, -47, 56, 60}, // UTurn
        {11, MirrorY, 17, 15, 46, 7, 104, 47, -56, 60}, // PincerNormal
        {11, 0, 56, 21, 320, 5, 104, -47, 47, 60}, // SandFork
        {11, 0, 61, 11, 326, 5, 104, 47, -47, 60}, // Split
        {11, MirrorY, 61, 10, 326, 5, 116, 47, -47, 61}, // Split
        {3, 0, 0, 0, 520, 0, 104, 0, 0, 54}, // StraightShooterEnemy
        {11, MirrorY, 56, 21, 668, 5, 104, 47, -36, 60}, // SandFork
        {11, 0, 17, 14, 923, 6, 104, -47, 63, 60}, // PincerNormal
        {11, MirrorY, 17, 12, 930, 7, 104, 47, -63, 60}, // PincerNormal
        {11, 0, 19, 0, 950, 0, 104, -30, 51, 60}, // SweeperNormal
        // チャプター2: 固定輪の後を加速輪が追い、掃射の合間に二股の扇が左右から開く
        {11, 0, 18, 0, 60, 0, 104, -50, 29, 60}, // RingDropNormal
        {11, MirrorY, 18, 0, 60, 0, 104, 50, -29, 60}, // RingDropNormal
        {11, 0, 62, 21, 157, 9, 104, -47, 35, 60}, // UTurn
        {11, 0, 19, 5, 380, 27, 104, -40, 51, 60}, // SweeperNormal
        {11, MirrorY, 17, 14, 572, 10, 104, 47, -54, 60}, // PincerNormal
        {11, MirrorY, 19, 5, 600, 27, 104, 40, -51, 60}, // SweeperNormal
        {6, 0, 0, 0, 760, 0, 104, 0, 0, 54}, // SquareShooterEnemy
        {11, 0, 61, 7, 882, 10, 104, -47, 59, 60}, // Split
        {11, MirrorY, 61, 7, 882, 10, 121, -47, 59, 62}, // Split
        {11, MirrorY, 56, 12, 891, 11, 104, 47, -59, 60}, // SandFork
        {11, 0, 18, 0, 950, 0, 104, 0, 0, 60}, // RingDropNormal
        // チャプター3: 対の四角砲に続く三波。再照準の扇から上下の挟撃へ移る
        {6, 0, 0, 0, 100, 0, 104, -60, 38, 54}, // SquareShooterEnemy
        {6, 0, 0, 0, 100, 0, 104, 60, -38, 54}, // SquareShooterEnemy
        {11, 0, 62, 14, 212, 9, 104, -47, 61, 60}, // UTurn
        {11, MirrorY, 56, 13, 220, 10, 104, 47, -61, 60}, // SandFork
        {11, 0, 61, 11, 512, 8, 104, 47, -51, 60}, // Split
        {11, MirrorY, 61, 10, 512, 8, 119, 47, -51, 62}, // Split
        {11, 0, 17, 17, 815, 8, 104, -47, 49, 60}, // PincerNormal
        {11, MirrorY, 17, 17, 822, 8, 104, 47, -49, 60}, // PincerNormal
        {11, 0, 18, 0, 960, 0, 104, 0, 0, 60}, // RingDropNormal
        // チャプター4: 四角い輪のトンネルを抜ける間に、護衛が二股の遅延弾を広げる
        {11, 0, 20, 0, 40, 0, 104, 0, 0, 60}, // SquareCoreNormal
        {11, 0, 62, 12, 162, 9, 104, -47, 54, 60}, // UTurn
        {11, MirrorY, 17, 12, 170, 9, 104, 47, -54, 60}, // PincerNormal
        {11, 0, 61, 9, 512, 10, 104, -47, 47, 60}, // Split
        {11, MirrorY, 61, 9, 512, 10, 121, -47, 47, 62}, // Split
        {11, 0, 56, 12, 868, 9, 104, -47, 44, 60}, // SandFork
        {11, MirrorY, 56, 11, 876, 9, 104, 47, -44, 60}, // SandFork
    };
    inline constexpr std::uint8_t Stage2NormalChapterFirstRule[] = {0, 10, 21, 30, 37};
    inline constexpr Sheet Stage2Normal {Stage2NormalRules, Stage2NormalChapterFirstRule, 1200, 4};
}
