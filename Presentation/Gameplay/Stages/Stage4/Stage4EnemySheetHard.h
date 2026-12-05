#pragma once

// 自動生成ファイル: 直接編集せず Stage4EnemySheetHard.json を Tools/StageEditor.html で編集すること

#include "../Common/StageDefinition.h"

/**
 * @brief HARD用のStage4敵出現シート
 *
 * Ruleは { 敵構成種別, フラグ, スクリプト番号, 出現回数, 開始フレーム, 出現間隔,
 * 2D出現X(1/40), レール出現X(1/100), 出現Y(1/64), レール出現Z } の順で指定する
 */
namespace SpawnSheet {
    inline constexpr Rule Stage4HardRules[] = {
        // チャプター1: 速度差のある砲列と車線を変える護衛。レーザーの後から波形列が迫る
        {11, 0, 45, 0, 60, 0, 104, -50, 32, 60}, // GunshipHard
        {11, MirrorY, 45, 0, 60, 0, 104, 50, -32, 60}, // GunshipHard
        {11, 0, 65, 29, 80, 5, 104, -47, 45, 60}, // PassReturn
        {11, 0, 45, 0, 320, 0, 104, 0, 0, 60}, // GunshipHard
        {11, MirrorY, 2, 25, 358, 5, 104, 47, -46, 60}, // ArcHard
        {11, 0, 46, 0, 560, 0, 104, -40, 61, 60}, // StraferHard
        {11, 0, 58, 22, 665, 5, 104, -47, 51, 60}, // Slipstream
        {11, 0, 61, 11, 672, 5, 104, 47, -51, 60}, // Split
        {11, MirrorY, 61, 10, 672, 5, 116, 47, -51, 61}, // Split
        {11, MirrorY, 46, 0, 780, 0, 104, 40, -61, 60}, // StraferHard
        {9, 0, 0, 0, 950, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 8, 17, 1015, 6, 104, -47, 27, 60}, // WaveHard
        {11, 0, 45, 0, 1180, 0, 104, -60, 35, 60}, // GunshipHard
        {11, MirrorY, 45, 0, 1180, 0, 104, 60, -35, 60}, // GunshipHard
        {11, 0, 2, 17, 1280, 6, 104, -47, 59, 60}, // ArcHard
        {11, MirrorY, 2, 17, 1288, 6, 104, 47, -59, 60}, // ArcHard
        // チャプター2: レーザーの間で横移動する扇を抜け、爆撃機の散弾をかわす
        {9, 0, 0, 0, 20, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 65, 17, 145, 9, 104, -47, 55, 60}, // PassReturn
        {11, 0, 46, 0, 150, 0, 104, -30, 61, 60}, // StraferHard
        {11, MirrorY, 21, 17, 153, 9, 104, 47, -55, 60}, // PincerHard
        {11, MirrorY, 46, 0, 380, 0, 104, 30, -61, 60}, // StraferHard
        {11, MirrorY, 58, 28, 428, 8, 104, 47, -45, 60}, // Slipstream
        {11, 0, 47, 0, 560, 0, 104, 0, 0, 60}, // BomberHard
        {9, 0, 0, 0, 760, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 61, 14, 821, 8, 104, -47, 35, 60}, // Split
        {11, MirrorY, 61, 14, 821, 8, 119, -47, 35, 62}, // Split
        {11, 0, 45, 0, 1060, 0, 104, -50, 32, 60}, // GunshipHard
        {11, MirrorY, 45, 0, 1060, 0, 104, 50, -32, 60}, // GunshipHard
        {11, 0, 58, 22, 1200, 8, 104, -47, 51, 60}, // Slipstream
        {11, MirrorY, 58, 22, 1207, 8, 104, 47, -51, 60}, // Slipstream
        {3, 0, 0, 0, 1320, 0, 104, 0, 70, 40}, // StraightShooterEnemy
        // チャプター3: 爆撃機の散弾に反転アーク、ミサイル、車線を横切る扇が続く
        {11, 0, 47, 0, 60, 0, 104, -50, 32, 60}, // BomberHard
        {11, MirrorY, 65, 28, 115, 8, 104, 47, -44, 60}, // PassReturn
        {11, MirrorY, 47, 0, 260, 0, 104, 50, -32, 60}, // BomberHard
        {11, 0, 2, 19, 426, 8, 104, -47, 45, 60}, // ArcHard
        {11, MirrorY, 2, 18, 433, 7, 104, 47, -45, 60}, // ArcHard
        {11, 0, 46, 0, 620, 0, 104, -60, 61, 60}, // StraferHard
        {11, MirrorY, 46, 0, 620, 0, 104, 60, -61, 60}, // StraferHard
        {11, 0, 61, 9, 782, 10, 104, 47, -29, 60}, // Split
        {11, MirrorY, 61, 8, 782, 10, 121, 47, -29, 62}, // Split
        {8, 0, 0, 0, 820, 0, 46, -40, -59, 60}, // MissileShooterEnemy
        {8, 0, 0, 0, 900, 0, 46, 40, -59, 60}, // MissileShooterEnemy
        {9, 0, 0, 0, 1050, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 58, 17, 1140, 8, 104, -47, 55, 60}, // Slipstream
        {11, MirrorY, 58, 17, 1147, 8, 104, 47, -55, 60}, // Slipstream
        {11, 0, 45, 0, 1260, 0, 104, 0, 0, 60}, // GunshipHard
        // チャプター4: 迎撃機の多重輪をくぐり、両脇の車線から護衛が扇を広げる
        {11, 0, 48, 0, 40, 0, 104, 0, 0, 60}, // InterceptorHard
        {11, 0, 65, 14, 184, 9, 104, -47, 50, 60}, // PassReturn
        {11, MirrorY, 58, 14, 192, 9, 104, 47, -50, 60}, // Slipstream
        {11, MirrorY, 2, 24, 470, 8, 104, 47, -46, 60}, // ArcHard
        {11, 0, 46, 0, 760, 0, 104, -50, 61, 60}, // StraferHard
        {11, 0, 61, 12, 785, 7, 104, -47, 38, 60}, // Split
        {11, MirrorY, 61, 12, 785, 7, 118, -47, 38, 62}, // Split
        {11, MirrorY, 46, 0, 960, 0, 104, 50, -61, 60}, // StraferHard
        {9, 0, 0, 0, 1150, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 21, 17, 1190, 10, 104, -47, 61, 60}, // PincerHard
        {11, MirrorY, 21, 17, 1199, 10, 104, 47, -61, 60}, // PincerHard
        // チャプター5: レーザーと双発の爆撃機を、上下から車線を変える護衛が挟む
        {9, 0, 0, 0, 20, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 47, 0, 120, 0, 104, -50, 29, 60}, // BomberHard
        {11, MirrorY, 47, 0, 120, 0, 104, 50, -29, 60}, // BomberHard
        {11, 0, 65, 19, 234, 9, 104, -47, 54, 60}, // PassReturn
        {11, MirrorY, 58, 19, 242, 9, 104, 47, -54, 60}, // Slipstream
        {11, 0, 46, 0, 520, 0, 104, -30, 61, 60}, // StraferHard
        {11, 0, 61, 15, 619, 7, 104, 47, -46, 60}, // Split
        {11, MirrorY, 61, 14, 619, 7, 118, 47, -46, 62}, // Split
        {11, MirrorY, 46, 0, 700, 0, 104, 30, -61, 60}, // StraferHard
        {9, 0, 0, 0, 900, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 45, 0, 1050, 0, 104, -60, 35, 60}, // GunshipHard
        {11, MirrorY, 45, 0, 1050, 0, 104, 60, -35, 60}, // GunshipHard
        {11, 0, 58, 18, 1060, 8, 104, -47, 46, 60}, // Slipstream
        {11, MirrorY, 58, 17, 1067, 8, 104, 47, -46, 60}, // Slipstream
        {7, 0, 0, 0, 1250, 0, 64, 0, 70, 40}, // DiveRusherEnemy
    };
    inline constexpr std::uint8_t Stage4HardChapterFirstRule[] = {0, 16, 31, 46, 57, 72};
    inline constexpr Sheet Stage4Hard {Stage4HardRules, Stage4HardChapterFirstRule, 1500, 5};
}
