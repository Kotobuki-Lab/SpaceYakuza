#pragma once

// 自動生成ファイル: 直接編集せず Stage5EnemySheetNormal.json を Tools/StageEditor.html で編集すること

#include "../Common/StageDefinition.h"

/**
 * @brief NORMAL用のStage5敵出現シート
 *
 * Ruleは { 敵構成種別, フラグ, スクリプト番号, 出現回数, 開始フレーム, 出現間隔,
 * 2D出現X(1/40), レール出現X(1/100), 出現Y(1/64), レール出現Z } の順で指定する
 */
namespace SpawnSheet {
    inline constexpr Rule Stage5NormalRules[] = {
        // チャプター1: 総力戦の始まり: これまでの敵が順に現れ、避け方を次々に切り替える
        {11, 0, 1, 4, 60, 14, 104, -50, 48, 60}, // ArcNormal
        {11, MirrorY, 1, 4, 60, 14, 104, 50, -48, 60}, // ArcNormal
        {11, 0, 51, 0, 280, 0, 104, -50, 32, 60}, // SentinelNormal
        {11, MirrorY, 51, 0, 340, 0, 104, 50, -32, 60}, // SentinelNormal
        {11, 0, 29, 2, 620, 20, 104, -60, 51, 60}, // GullNormal
        {11, MirrorY, 29, 2, 620, 20, 104, 60, -51, 60}, // GullNormal
        {11, 0, 17, 3, 860, 16, 104, -60, 58, 60}, // PincerNormal
        {11, MirrorY, 17, 3, 860, 16, 104, 60, -58, 60}, // PincerNormal
        {9, 0, 0, 0, 1060, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 7, 4, 1180, 20, 104, -40, 19, 60}, // WaveNormal
        {11, MirrorY, 30, 0, 1380, 0, 104, 40, -26, 60}, // SpinnerNormal
        {11, 0, 1, 4, 1600, 12, 104, -60, 48, 60}, // ArcNormal
        {11, MirrorY, 1, 4, 1600, 12, 104, 60, -48, 60}, // ArcNormal
        // チャプター2: 嵐の中の重ね撃ち: 速さ違いの列、横向きの壁、海から浮かぶ敵が重なる
        {11, 0, 41, 0, 60, 0, 104, -50, 32, 60}, // GunshipNormal
        {11, MirrorY, 41, 0, 60, 0, 104, 50, -32, 60}, // GunshipNormal
        {11, 0, 1, 4, 180, 14, 104, -60, 48, 60}, // ArcNormal
        {11, MirrorY, 1, 4, 180, 14, 104, 60, -48, 60}, // ArcNormal
        {11, 0, 42, 0, 320, 0, 104, -40, 61, 60}, // StraferNormal
        {11, MirrorY, 42, 0, 500, 0, 104, 40, -61, 60}, // StraferNormal
        {11, 0, 51, 0, 700, 0, 104, 0, 0, 60}, // SentinelNormal
        {11, 0, 31, 3, 900, 25, 104, 40, -90, 60}, // SeaRiseNormal
        {11, 0, 43, 0, 1100, 0, 104, -50, 32, 60}, // BomberNormal
        {7, 0, 0, 0, 1250, 0, 64, 0, -64, 40}, // DiveRusherEnemy
        {11, 0, 17, 3, 1400, 16, 104, -70, 58, 60}, // PincerNormal
        {11, MirrorY, 17, 3, 1400, 16, 104, 70, -58, 60}, // PincerNormal
        {11, 0, 4, 0, 1620, 0, 104, -50, 35, 60}, // StopFanNormal
        {11, MirrorY, 4, 0, 1620, 0, 104, 50, -35, 60}, // StopFanNormal
        // チャプター3: TAYAMA浮上: 中型機「番人」の後、逆回りの回転砲と番兵の挟み撃ち
        {11, 0, 52, 0, 40, 0, 104, 0, 0, 60}, // WardenNormal
        {11, 0, 1, 3, 760, 16, 104, -60, 51, 60}, // ArcNormal
        {11, MirrorY, 1, 3, 760, 16, 104, 60, -51, 60}, // ArcNormal
        {11, 0, 29, 2, 1020, 20, 104, -70, 54, 60}, // GullNormal
        {11, MirrorY, 29, 2, 1020, 20, 104, 70, -54, 60}, // GullNormal
        {11, 0, 30, 0, 1240, 0, 104, -50, 35, 60}, // SpinnerNormal
        {11, MirrorY, 30, 0, 1240, 0, 104, 50, -35, 60}, // SpinnerNormal
        {11, 0, 17, 3, 1340, 16, 104, -60, 58, 60}, // PincerNormal
        {11, MirrorY, 17, 3, 1340, 16, 104, 60, -58, 60}, // PincerNormal
        {8, 0, 0, 0, 1400, 0, 64, 80, -102, 60}, // MissileShooterEnemy
        {11, 0, 51, 0, 1560, 0, 104, -50, 32, 60}, // SentinelNormal
        {11, MirrorY, 51, 0, 1560, 0, 104, 50, -32, 60}, // SentinelNormal
    };
    inline constexpr std::uint8_t Stage5NormalChapterFirstRule[] = {0, 13, 27, 39};
    inline constexpr Sheet Stage5Normal {Stage5NormalRules, Stage5NormalChapterFirstRule, 1800, 3};
}
