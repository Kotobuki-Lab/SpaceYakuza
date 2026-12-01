#pragma once

// 自動生成ファイル: 直接編集せず Stage5EnemySheetHard.json を Tools/StageEditor.html で編集すること

#include "../Common/StageDefinition.h"

/**
 * @brief HARD用のStage5敵出現シート
 *
 * Ruleは { 敵構成種別, フラグ, スクリプト番号, 出現回数, 開始フレーム, 出現間隔,
 * 2D出現X(1/40), レール出現X(1/100), 出現Y(1/64), レール出現Z } の順で指定する
 */
namespace SpawnSheet {
    inline constexpr Rule Stage5HardRules[] = {
        // チャプター1: 総力戦の始まり: これまでの敵が順に現れ、避け方を次々に切り替える
        {11, 0, 2, 4, 60, 14, 104, -50, 48, 60}, // ArcHard
        {11, MirrorY, 2, 4, 60, 14, 104, 50, -48, 60}, // ArcHard
        {11, 0, 53, 0, 280, 0, 104, -50, 32, 60}, // SentinelHard
        {11, MirrorY, 53, 0, 340, 0, 104, 50, -32, 60}, // SentinelHard
        {1, 0, 0, 0, 480, 0, 64, 70, 0, 60}, // HeavyEnemy
        {11, 0, 33, 2, 620, 20, 104, -60, 51, 60}, // GullHard
        {11, MirrorY, 33, 2, 620, 20, 104, 60, -51, 60}, // GullHard
        {11, 0, 21, 3, 860, 16, 104, -60, 58, 60}, // PincerHard
        {11, MirrorY, 21, 3, 860, 16, 104, 60, -58, 60}, // PincerHard
        {9, 0, 0, 0, 1060, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 8, 4, 1180, 20, 104, -40, 19, 60}, // WaveHard
        {11, MirrorY, 34, 0, 1380, 0, 104, 40, -26, 60}, // SpinnerHard
        {9, 0, 0, 0, 1500, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 2, 4, 1600, 12, 104, -60, 48, 60}, // ArcHard
        {11, MirrorY, 2, 4, 1600, 12, 104, 60, -48, 60}, // ArcHard
        // チャプター2: 嵐の中の重ね撃ち: 速さ違いの列、横向きの壁、海から浮かぶ敵が重なる
        {11, 0, 45, 0, 60, 0, 104, -50, 32, 60}, // GunshipHard
        {11, MirrorY, 45, 0, 60, 0, 104, 50, -32, 60}, // GunshipHard
        {11, 0, 2, 4, 180, 14, 104, -60, 48, 60}, // ArcHard
        {11, MirrorY, 2, 4, 180, 14, 104, 60, -48, 60}, // ArcHard
        {11, 0, 46, 0, 320, 0, 104, -40, 61, 60}, // StraferHard
        {11, MirrorY, 46, 0, 500, 0, 104, 40, -61, 60}, // StraferHard
        {11, 0, 53, 0, 700, 0, 104, 0, 0, 60}, // SentinelHard
        {11, 0, 35, 3, 900, 25, 104, 40, -90, 60}, // SeaRiseHard
        {11, 0, 47, 0, 1100, 0, 104, -50, 32, 60}, // BomberHard
        {11, MirrorY, 47, 0, 1100, 0, 104, 50, -32, 60}, // BomberHard
        {7, 0, 0, 0, 1250, 0, 64, 0, -64, 40}, // DiveRusherEnemy
        {11, 0, 21, 3, 1400, 16, 104, -70, 58, 60}, // PincerHard
        {11, MirrorY, 21, 3, 1400, 16, 104, 70, -58, 60}, // PincerHard
        {11, 0, 5, 0, 1620, 0, 104, -50, 35, 60}, // StopFanHard
        {11, MirrorY, 5, 0, 1620, 0, 104, 50, -35, 60}, // StopFanHard
        // チャプター3: TAYAMA浮上: 中型機「番人」の後、逆回りの回転砲と番兵の挟み撃ち
        {11, 0, 54, 0, 40, 0, 104, 0, 0, 60}, // WardenHard
        {11, 0, 2, 3, 760, 16, 104, -60, 51, 60}, // ArcHard
        {11, MirrorY, 2, 3, 760, 16, 104, 60, -51, 60}, // ArcHard
        {11, 0, 35, 3, 900, 25, 104, 0, -90, 60}, // SeaRiseHard
        {11, 0, 33, 2, 1020, 20, 104, -70, 54, 60}, // GullHard
        {11, MirrorY, 33, 2, 1020, 20, 104, 70, -54, 60}, // GullHard
        {11, 0, 34, 0, 1240, 0, 104, -50, 35, 60}, // SpinnerHard
        {11, MirrorY, 34, 0, 1240, 0, 104, 50, -35, 60}, // SpinnerHard
        {11, 0, 21, 3, 1340, 16, 104, -60, 58, 60}, // PincerHard
        {11, MirrorY, 21, 3, 1340, 16, 104, 60, -58, 60}, // PincerHard
        {8, 0, 0, 0, 1400, 0, 64, 80, -102, 60}, // MissileShooterEnemy
        {11, 0, 53, 0, 1560, 0, 104, -50, 32, 60}, // SentinelHard
        {11, MirrorY, 53, 0, 1560, 0, 104, 50, -32, 60}, // SentinelHard
    };
    inline constexpr std::uint8_t Stage5HardChapterFirstRule[] = {0, 15, 30, 43};
    inline constexpr Sheet Stage5Hard {Stage5HardRules, Stage5HardChapterFirstRule, 1800, 3};
}
