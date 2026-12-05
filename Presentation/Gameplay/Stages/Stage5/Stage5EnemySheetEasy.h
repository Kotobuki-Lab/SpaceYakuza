#pragma once

// 自動生成ファイル: 直接編集せず Stage5EnemySheetEasy.json を Tools/StageEditor.html で編集すること

#include "../Common/StageDefinition.h"

/**
 * @brief EASY用のStage5敵出現シート
 *
 * Ruleは { 敵構成種別, フラグ, スクリプト番号, 出現回数, 開始フレーム, 出現間隔,
 * 2D出現X(1/40), レール出現X(1/100), 出現Y(1/64), レール出現Z } の順で指定する
 */
namespace SpawnSheet {
    inline constexpr Rule Stage5EasyRules[] = {
        // チャプター1: 彗星の列から停止する雷の輪へ。レーザーの後は曲射と反転アークに切り替わる
        {11, 0, 66, 12, 55, 10, 104, -47, 54, 60}, // Spiral
        {11, MirrorY, 55, 12, 62, 10, 104, 47, -54, 60}, // Comet
        {11, 0, 49, 0, 280, 0, 104, -50, 32, 60}, // SentinelEasy
        {11, 0, 60, 17, 370, 11, 104, -47, 38, 60}, // Circle
        {11, 0, 25, 9, 666, 14, 104, -47, 56, 60}, // GullEasy
        {11, MirrorY, 25, 9, 676, 14, 104, 47, -56, 60}, // GullEasy
        {11, 0, 61, 6, 960, 10, 104, -47, 51, 60}, // Split
        {11, MirrorY, 61, 6, 960, 10, 121, -47, 51, 62}, // Split
        {11, MirrorY, 58, 12, 967, 10, 104, 47, -51, 60}, // Slipstream
        {9, 0, 0, 0, 1060, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, MirrorY, 64, 17, 1285, 10, 104, 47, -48, 60}, // Snake
        {11, 0, 0, 11, 1550, 10, 104, -47, 52, 60}, // ArcEasy
        {11, MirrorY, 0, 11, 1557, 10, 104, 47, -52, 60}, // ArcEasy
        // チャプター2: 速度差の砲列、砂の遅延扇、海面の曲射に続き、停止する雷の輪を抜ける
        {11, 0, 37, 0, 60, 0, 104, -50, 32, 60}, // GunshipEasy
        {11, MirrorY, 37, 0, 60, 0, 104, 50, -32, 60}, // GunshipEasy
        {11, 0, 62, 20, 100, 8, 104, -47, 38, 60}, // UTurn
        {11, 0, 38, 0, 320, 0, 104, -40, 61, 60}, // StraferEasy
        {11, 0, 56, 13, 373, 10, 104, -47, 54, 60}, // SandFork
        {11, MirrorY, 56, 12, 381, 11, 104, 47, -54, 60}, // SandFork
        {11, MirrorY, 38, 0, 500, 0, 104, 40, -61, 60}, // StraferEasy
        {11, MirrorY, 65, 17, 694, 10, 104, 47, -51, 60}, // PassReturn
        {11, 0, 49, 0, 700, 0, 104, 0, 0, 60}, // SentinelEasy
        {11, 0, 27, 5, 900, 15, 104, 40, -90, 60}, // SeaRiseEasy
        {11, 0, 59, 16, 1030, 9, 104, -47, 42, 60}, // ForkLightning
        {7, 0, 0, 0, 1250, 0, 64, 0, -64, 40}, // DiveRusherEnemy
        {11, 0, 13, 12, 1370, 11, 104, -47, 54, 60}, // PincerEasy
        {11, MirrorY, 13, 12, 1378, 11, 104, 47, -54, 60}, // PincerEasy
        // チャプター3: ウォーデンの交互扇が停止後に再照準。護衛の雷輪と加速弾の間を抜ける
        {11, 0, 50, 0, 40, 0, 104, 0, 0, 60}, // WardenEasy
        {11, 0, 63, 9, 190, 13, 104, -47, 51, 60}, // Loop
        {11, MirrorY, 59, 9, 199, 13, 104, 47, -51, 60}, // ForkLightning
        {11, MirrorY, 64, 15, 508, 11, 104, 47, -40, 60}, // Snake
        {11, 0, 25, 8, 815, 14, 104, -47, 55, 60}, // GullEasy
        {11, MirrorY, 25, 8, 826, 14, 104, 47, -55, 60}, // GullEasy
        {11, MirrorY, 60, 14, 1110, 12, 104, 47, -48, 60}, // Circle
        {11, 0, 26, 0, 1240, 0, 104, -50, 35, 60}, // SpinnerEasy
        {8, 0, 0, 0, 1400, 0, 64, 80, -102, 60}, // MissileShooterEnemy
        {11, 0, 56, 9, 1460, 13, 104, -47, 58, 60}, // SandFork
        {11, MirrorY, 56, 9, 1469, 13, 104, 47, -58, 60}, // SandFork
    };
    inline constexpr std::uint8_t Stage5EasyChapterFirstRule[] = {0, 13, 27, 38};
    inline constexpr Sheet Stage5Easy {Stage5EasyRules, Stage5EasyChapterFirstRule, 1800, 3};
}
