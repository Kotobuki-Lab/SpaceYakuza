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
        // チャプター1: 上下から挟み撃ち: 偶数弾は自機の左右へ飛ぶので、止まっていれば当たらない
        {11, 0, 13, 3, 40, 16, 104, -50, 54, 60}, // PincerEasy
        {11, MirrorY, 13, 3, 40, 16, 104, 50, -54, 60}, // PincerEasy
        {11, 0, 13, 3, 300, 16, 104, -70, 54, 60}, // PincerEasy
        {11, MirrorY, 13, 3, 300, 16, 104, 70, -54, 60}, // PincerEasy
        {3, 0, 0, 0, 520, 0, 104, 0, 0, 54}, // StraightShooterEnemy
        {11, 0, 13, 3, 680, 12, 104, -40, 54, 60}, // PincerEasy
        {11, MirrorY, 13, 3, 680, 12, 104, 40, -54, 60}, // PincerEasy
        {11, 0, 15, 0, 950, 0, 104, -30, 51, 60}, // SweeperEasy
        // チャプター2: 固定弾と流し撃ち: 狙わない全周弾の隙間に入り、流し撃ちは動き続けてかわす
        {11, 0, 14, 0, 60, 0, 104, -50, 29, 60}, // RingDropEasy
        {11, MirrorY, 14, 0, 60, 0, 104, 50, -29, 60}, // RingDropEasy
        {11, 0, 15, 3, 380, 45, 104, -40, 51, 60}, // SweeperEasy
        {11, MirrorY, 15, 3, 600, 45, 104, 40, -51, 60}, // SweeperEasy
        {6, 0, 0, 0, 760, 0, 104, 0, 0, 54}, // SquareShooterEnemy
        {11, 0, 14, 0, 950, 0, 104, 0, 0, 60}, // RingDropEasy
        // チャプター3: 中型機: 回る4方向弾、偶数弾の壁、ずれる固定リング
        {11, 0, 16, 0, 40, 0, 104, 0, 0, 60}, // SquareCoreEasy
        {11, 0, 13, 3, 520, 20, 104, -70, 58, 60}, // PincerEasy
        {11, MirrorY, 13, 3, 520, 20, 104, 70, -58, 60}, // PincerEasy
        {11, 0, 13, 3, 860, 20, 104, -70, 58, 60}, // PincerEasy
        {11, MirrorY, 13, 3, 860, 20, 104, 70, -58, 60}, // PincerEasy
    };
    inline constexpr std::uint8_t Stage2EasyChapterFirstRule[] = {0, 8, 14, 19};
    inline constexpr Sheet Stage2Easy {Stage2EasyRules, Stage2EasyChapterFirstRule, 1200, 3};
}
