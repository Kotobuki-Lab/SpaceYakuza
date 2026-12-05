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
        // チャプター1: 彗星の列から停止する雷の輪へ。レーザーの後は曲射と反転アークに切り替わる
        {11, 0, 66, 15, 55, 7, 104, -47, 54, 60}, // Spiral
        {11, MirrorY, 55, 15, 62, 7, 104, 47, -54, 60}, // Comet
        {11, 0, 51, 0, 280, 0, 104, -50, 32, 60}, // SentinelNormal
        {11, MirrorY, 51, 0, 340, 0, 104, 50, -32, 60}, // SentinelNormal
        {11, 0, 60, 20, 370, 8, 104, -47, 38, 60}, // Circle
        {11, 0, 29, 11, 666, 10, 104, -47, 56, 60}, // GullNormal
        {11, MirrorY, 29, 11, 676, 10, 104, 47, -56, 60}, // GullNormal
        {11, 0, 61, 8, 960, 7, 104, -47, 51, 60}, // Split
        {11, MirrorY, 61, 7, 960, 7, 118, -47, 51, 62}, // Split
        {11, MirrorY, 58, 15, 967, 7, 104, 47, -51, 60}, // Slipstream
        {9, 0, 0, 0, 1060, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, MirrorY, 64, 20, 1285, 8, 104, 47, -48, 60}, // Snake
        {11, MirrorY, 30, 0, 1380, 0, 104, 40, -26, 60}, // SpinnerNormal
        {11, 0, 1, 21, 1550, 7, 104, -47, 52, 60}, // ArcNormal
        {11, MirrorY, 1, 21, 1557, 7, 104, 47, -52, 60}, // ArcNormal
        // チャプター2: 速度差の砲列、砂の遅延扇、海面の曲射に続き、停止する雷の輪を抜ける
        {11, 0, 41, 0, 60, 0, 104, -50, 32, 60}, // GunshipNormal
        {11, MirrorY, 41, 0, 60, 0, 104, 50, -32, 60}, // GunshipNormal
        {11, 0, 62, 25, 100, 7, 104, -47, 38, 60}, // UTurn
        {11, 0, 42, 0, 320, 0, 104, -40, 61, 60}, // StraferNormal
        {11, 0, 56, 18, 373, 9, 104, -47, 54, 60}, // SandFork
        {11, MirrorY, 56, 17, 381, 9, 104, 47, -54, 60}, // SandFork
        {11, MirrorY, 42, 0, 500, 0, 104, 40, -61, 60}, // StraferNormal
        {11, MirrorY, 65, 23, 694, 8, 104, 47, -51, 60}, // PassReturn
        {11, 0, 51, 0, 700, 0, 104, 0, 0, 60}, // SentinelNormal
        {11, 0, 31, 5, 900, 15, 104, 40, -90, 60}, // SeaRiseNormal
        {11, 0, 59, 20, 1030, 8, 104, -47, 42, 60}, // ForkLightning
        {11, 0, 43, 0, 1100, 0, 104, -50, 32, 60}, // BomberNormal
        {7, 0, 0, 0, 1250, 0, 64, 0, -64, 40}, // DiveRusherEnemy
        {11, 0, 17, 17, 1370, 9, 104, -47, 54, 60}, // PincerNormal
        {11, MirrorY, 17, 17, 1378, 9, 104, 47, -54, 60}, // PincerNormal
        {11, 0, 4, 0, 1620, 0, 104, -50, 35, 60}, // StopFanNormal
        {11, MirrorY, 4, 0, 1620, 0, 104, 50, -35, 60}, // StopFanNormal
        // チャプター3: ウォーデンの交互扇が停止後に再照準。護衛の雷輪と加速弾の間を抜ける
        {11, 0, 52, 0, 40, 0, 104, 0, 0, 60}, // WardenNormal
        {11, 0, 63, 13, 190, 10, 104, -47, 51, 60}, // Loop
        {11, MirrorY, 59, 13, 199, 10, 104, 47, -51, 60}, // ForkLightning
        {11, MirrorY, 64, 20, 508, 9, 104, 47, -40, 60}, // Snake
        {11, 0, 29, 9, 815, 13, 104, -47, 55, 60}, // GullNormal
        {11, MirrorY, 29, 9, 826, 13, 104, 47, -55, 60}, // GullNormal
        {11, MirrorY, 60, 19, 1110, 9, 104, 47, -48, 60}, // Circle
        {11, 0, 30, 0, 1240, 0, 104, -50, 35, 60}, // SpinnerNormal
        {11, MirrorY, 30, 0, 1240, 0, 104, 50, -35, 60}, // SpinnerNormal
        {8, 0, 0, 0, 1400, 0, 64, 80, -102, 60}, // MissileShooterEnemy
        {11, 0, 56, 12, 1460, 11, 104, -47, 58, 60}, // SandFork
        {11, MirrorY, 56, 12, 1469, 11, 104, 47, -58, 60}, // SandFork
        {11, 0, 51, 0, 1560, 0, 104, -50, 32, 60}, // SentinelNormal
        {11, MirrorY, 51, 0, 1560, 0, 104, 50, -32, 60}, // SentinelNormal
    };
    inline constexpr std::uint8_t Stage5NormalChapterFirstRule[] = {0, 15, 32, 46};
    inline constexpr Sheet Stage5Normal {Stage5NormalRules, Stage5NormalChapterFirstRule, 1800, 3};
}
