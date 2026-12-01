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
        // チャプター1: 上下から挟み撃ち: 偶数弾は自機の左右へ飛ぶので、止まっていれば当たらない
        {11, 0, 17, 4, 40, 16, 104, -50, 54, 60}, // PincerNormal
        {11, MirrorY, 17, 4, 40, 16, 104, 50, -54, 60}, // PincerNormal
        {11, 0, 17, 4, 300, 16, 104, -70, 54, 60}, // PincerNormal
        {11, MirrorY, 17, 4, 300, 16, 104, 70, -54, 60}, // PincerNormal
        {3, 0, 0, 0, 520, 0, 104, 0, 0, 54}, // StraightShooterEnemy
        {11, 0, 17, 5, 680, 12, 104, -40, 54, 60}, // PincerNormal
        {11, MirrorY, 17, 5, 680, 12, 104, 40, -54, 60}, // PincerNormal
        {11, 0, 19, 0, 950, 0, 104, -30, 51, 60}, // SweeperNormal
        // チャプター2: 固定弾と流し撃ち: 狙わない全周弾の隙間に入り、流し撃ちは動き続けてかわす
        {11, 0, 18, 0, 60, 0, 104, -50, 29, 60}, // RingDropNormal
        {11, MirrorY, 18, 0, 60, 0, 104, 50, -29, 60}, // RingDropNormal
        {11, 0, 19, 3, 380, 45, 104, -40, 51, 60}, // SweeperNormal
        {11, MirrorY, 19, 3, 600, 45, 104, 40, -51, 60}, // SweeperNormal
        {6, 0, 0, 0, 760, 0, 104, 0, 0, 54}, // SquareShooterEnemy
        {11, 0, 18, 0, 950, 0, 104, 0, 0, 60}, // RingDropNormal
        // チャプター3: 骨の門と正方形弾幕: 骨が来たら3Dで潜り、その前後に挟み撃ち
        {6, 0, 0, 0, 100, 0, 104, -60, 38, 54}, // SquareShooterEnemy
        {6, 0, 0, 0, 100, 0, 104, 60, -38, 54}, // SquareShooterEnemy
        {11, 0, 17, 4, 420, 16, 104, -50, 54, 60}, // PincerNormal
        {11, MirrorY, 17, 4, 420, 16, 104, 50, -54, 60}, // PincerNormal
        {11, 0, 17, 4, 720, 16, 104, -70, 54, 60}, // PincerNormal
        {11, MirrorY, 17, 4, 720, 16, 104, 70, -54, 60}, // PincerNormal
        {11, 0, 18, 0, 960, 0, 104, 0, 0, 60}, // RingDropNormal
        // チャプター4: 中型機: 回る4方向弾、偶数弾の壁、ずれる固定リング
        {11, 0, 20, 0, 40, 0, 104, 0, 0, 60}, // SquareCoreNormal
        {11, 0, 17, 3, 520, 20, 104, -70, 58, 60}, // PincerNormal
        {11, MirrorY, 17, 3, 520, 20, 104, 70, -58, 60}, // PincerNormal
        {11, 0, 17, 3, 860, 20, 104, -70, 58, 60}, // PincerNormal
        {11, MirrorY, 17, 3, 860, 20, 104, 70, -58, 60}, // PincerNormal
    };
    inline constexpr std::uint8_t Stage2NormalChapterFirstRule[] = {0, 8, 14, 21, 26};
    inline constexpr Sheet Stage2Normal {Stage2NormalRules, Stage2NormalChapterFirstRule, 1200, 4};
}
