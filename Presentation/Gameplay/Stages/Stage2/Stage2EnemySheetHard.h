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
        // チャプター1: 上下から挟み撃ち: 偶数弾は自機の左右へ飛ぶので、止まっていれば当たらない
        {11, 0, 21, 4, 40, 16, 104, -50, 54, 60}, // PincerHard
        {11, MirrorY, 21, 4, 40, 16, 104, 50, -54, 60}, // PincerHard
        {11, 0, 21, 4, 300, 16, 104, -70, 54, 60}, // PincerHard
        {11, MirrorY, 21, 4, 300, 16, 104, 70, -54, 60}, // PincerHard
        {3, 0, 0, 0, 520, 0, 104, 0, 0, 54}, // StraightShooterEnemy
        {11, 0, 21, 5, 680, 12, 104, -40, 54, 60}, // PincerHard
        {11, MirrorY, 21, 5, 680, 12, 104, 40, -54, 60}, // PincerHard
        {11, 0, 23, 0, 950, 0, 104, -30, 51, 60}, // SweeperHard
        // チャプター2: 固定弾と流し撃ち: 狙わない全周弾の隙間に入り、流し撃ちは動き続けてかわす
        {11, 0, 22, 0, 60, 0, 104, -50, 29, 60}, // RingDropHard
        {11, MirrorY, 22, 0, 60, 0, 104, 50, -29, 60}, // RingDropHard
        {11, 0, 23, 3, 380, 45, 104, -40, 51, 60}, // SweeperHard
        {11, MirrorY, 23, 3, 600, 45, 104, 40, -51, 60}, // SweeperHard
        {6, 0, 0, 0, 760, 0, 104, 0, 0, 54}, // SquareShooterEnemy
        {11, 0, 22, 0, 950, 0, 104, 0, 0, 60}, // RingDropHard
        // チャプター3: 骨の門と正方形弾幕: 骨が来たら3Dで潜り、その前後に挟み撃ち
        {6, 0, 0, 0, 100, 0, 104, -60, 38, 54}, // SquareShooterEnemy
        {6, 0, 0, 0, 100, 0, 104, 60, -38, 54}, // SquareShooterEnemy
        {11, 0, 21, 4, 420, 16, 104, -50, 54, 60}, // PincerHard
        {11, MirrorY, 21, 4, 420, 16, 104, 50, -54, 60}, // PincerHard
        {11, 0, 21, 4, 720, 16, 104, -70, 54, 60}, // PincerHard
        {11, MirrorY, 21, 4, 720, 16, 104, 70, -54, 60}, // PincerHard
        {11, 0, 22, 0, 960, 0, 104, 0, 0, 60}, // RingDropHard
        // チャプター4: 中型機: 回る4方向弾、偶数弾の壁、ずれる固定リング
        {11, 0, 24, 0, 40, 0, 104, 0, 0, 60}, // SquareCoreHard
        {11, 0, 21, 3, 520, 20, 104, -70, 58, 60}, // PincerHard
        {11, MirrorY, 21, 3, 520, 20, 104, 70, -58, 60}, // PincerHard
        {11, 0, 21, 3, 860, 20, 104, -70, 58, 60}, // PincerHard
        {11, MirrorY, 21, 3, 860, 20, 104, 70, -58, 60}, // PincerHard
        // チャプター5: 総仕上げ: 固定弾の壁の中で、上下からの流し撃ちと挟み撃ち
        {11, 0, 22, 0, 40, 0, 104, -60, 32, 60}, // RingDropHard
        {11, MirrorY, 22, 0, 40, 0, 104, 60, -32, 60}, // RingDropHard
        {11, 0, 23, 3, 300, 40, 104, -40, 54, 60}, // SweeperHard
        {11, MirrorY, 23, 3, 300, 40, 104, 40, -54, 60}, // SweeperHard
        {11, 0, 22, 0, 600, 0, 104, 0, 0, 60}, // RingDropHard
        {11, 0, 21, 4, 700, 14, 104, -60, 54, 60}, // PincerHard
        {11, MirrorY, 21, 4, 700, 14, 104, 60, -54, 60}, // PincerHard
        {11, 0, 22, 0, 950, 0, 104, -60, 32, 60}, // RingDropHard
        {11, MirrorY, 22, 0, 950, 0, 104, 60, -32, 60}, // RingDropHard
    };
    inline constexpr std::uint8_t Stage2HardChapterFirstRule[] = {0, 8, 14, 21, 26, 35};
    inline constexpr Sheet Stage2Hard {Stage2HardRules, Stage2HardChapterFirstRule, 1200, 5};
}
