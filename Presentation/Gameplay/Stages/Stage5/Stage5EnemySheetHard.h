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
        // チャプター1: 彗星の列から停止する雷の輪へ。レーザーの後は曲射と反転アークに切り替わる
        {11, 0, 66, 21, 55, 7, 104, -47, 54, 60}, // Spiral
        {11, MirrorY, 55, 21, 62, 7, 104, 47, -54, 60}, // Comet
        {11, 0, 53, 0, 280, 0, 104, -50, 32, 60}, // SentinelHard
        {11, MirrorY, 53, 0, 340, 0, 104, 50, -32, 60}, // SentinelHard
        {11, 0, 60, 25, 370, 7, 104, -47, 38, 60}, // Circle
        {1, 0, 0, 0, 480, 0, 64, 70, 0, 60}, // HeavyEnemy
        {11, 0, 33, 14, 666, 9, 104, -47, 56, 60}, // GullHard
        {11, MirrorY, 33, 14, 676, 9, 104, 47, -56, 60}, // GullHard
        {11, 0, 61, 10, 960, 6, 104, -47, 51, 60}, // Split
        {11, MirrorY, 61, 10, 960, 6, 117, -47, 51, 61}, // Split
        {11, MirrorY, 58, 20, 967, 6, 104, 47, -51, 60}, // Slipstream
        {9, 0, 0, 0, 1060, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, MirrorY, 64, 25, 1285, 6, 104, 47, -48, 60}, // Snake
        {11, MirrorY, 34, 0, 1380, 0, 104, 40, -26, 60}, // SpinnerHard
        {9, 0, 0, 0, 1500, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 2, 24, 1550, 7, 104, -47, 52, 60}, // ArcHard
        {11, MirrorY, 2, 24, 1557, 7, 104, 47, -52, 60}, // ArcHard
        // チャプター2: 速度差の砲列、砂の遅延扇、海面の曲射に続き、停止する雷の輪を抜ける
        {11, 0, 45, 0, 60, 0, 104, -50, 32, 60}, // GunshipHard
        {11, MirrorY, 45, 0, 60, 0, 104, 50, -32, 60}, // GunshipHard
        {11, 0, 62, 29, 100, 7, 104, -47, 38, 60}, // UTurn
        {11, 0, 46, 0, 320, 0, 104, -40, 61, 60}, // StraferHard
        {11, 0, 56, 23, 373, 9, 104, -47, 54, 60}, // SandFork
        {11, MirrorY, 56, 22, 381, 9, 104, 47, -54, 60}, // SandFork
        {11, MirrorY, 46, 0, 500, 0, 104, 40, -61, 60}, // StraferHard
        {11, MirrorY, 65, 28, 694, 8, 104, 47, -51, 60}, // PassReturn
        {11, 0, 53, 0, 700, 0, 104, 0, 0, 60}, // SentinelHard
        {11, 0, 35, 4, 900, 19, 104, 40, -90, 60}, // SeaRiseHard
        {11, 0, 59, 25, 1030, 8, 104, -47, 42, 60}, // ForkLightning
        {11, 0, 47, 0, 1100, 0, 104, -50, 32, 60}, // BomberHard
        {11, MirrorY, 47, 0, 1100, 0, 104, 50, -32, 60}, // BomberHard
        {7, 0, 0, 0, 1250, 0, 64, 0, -64, 40}, // DiveRusherEnemy
        {11, 0, 21, 22, 1370, 9, 104, -47, 54, 60}, // PincerHard
        {11, MirrorY, 21, 22, 1378, 9, 104, 47, -54, 60}, // PincerHard
        {11, 0, 5, 0, 1620, 0, 104, -50, 35, 60}, // StopFanHard
        {11, MirrorY, 5, 0, 1620, 0, 104, 50, -35, 60}, // StopFanHard
        // チャプター3: ウォーデンの交互扇が停止後に再照準。護衛の雷輪と加速弾の間を抜ける
        {11, 0, 54, 0, 40, 0, 104, 0, 0, 60}, // WardenHard
        {11, 0, 63, 15, 190, 11, 104, -47, 51, 60}, // Loop
        {11, MirrorY, 59, 15, 199, 11, 104, 47, -51, 60}, // ForkLightning
        {11, MirrorY, 64, 25, 508, 9, 104, 47, -40, 60}, // Snake
        {11, 0, 33, 12, 815, 13, 104, -47, 55, 60}, // GullHard
        {11, MirrorY, 33, 12, 826, 13, 104, 47, -55, 60}, // GullHard
        {11, 0, 35, 5, 900, 15, 104, 0, -90, 60}, // SeaRiseHard
        {11, MirrorY, 60, 25, 1110, 10, 104, 47, -48, 60}, // Circle
        {11, 0, 34, 0, 1240, 0, 104, -50, 35, 60}, // SpinnerHard
        {11, MirrorY, 34, 0, 1240, 0, 104, 50, -35, 60}, // SpinnerHard
        {8, 0, 0, 0, 1400, 0, 64, 80, -102, 60}, // MissileShooterEnemy
        {11, 0, 56, 14, 1460, 10, 104, -47, 58, 60}, // SandFork
        {11, MirrorY, 56, 14, 1469, 10, 104, 47, -58, 60}, // SandFork
        {11, 0, 53, 0, 1560, 0, 104, -50, 32, 60}, // SentinelHard
        {11, MirrorY, 53, 0, 1560, 0, 104, 50, -32, 60}, // SentinelHard
    };
    inline constexpr std::uint8_t Stage5HardChapterFirstRule[] = {0, 17, 35, 50};
    inline constexpr Sheet Stage5Hard {Stage5HardRules, Stage5HardChapterFirstRule, 1800, 3};
}
