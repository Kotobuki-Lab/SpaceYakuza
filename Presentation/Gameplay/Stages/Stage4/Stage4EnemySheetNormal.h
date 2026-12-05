#pragma once

// 自動生成ファイル: 直接編集せず Stage4EnemySheetNormal.json を Tools/StageEditor.html で編集すること

#include "../Common/StageDefinition.h"

/**
 * @brief NORMAL用のStage4敵出現シート
 *
 * Ruleは { 敵構成種別, フラグ, スクリプト番号, 出現回数, 開始フレーム, 出現間隔,
 * 2D出現X(1/40), レール出現X(1/100), 出現Y(1/64), レール出現Z } の順で指定する
 */
namespace SpawnSheet {
    inline constexpr Rule Stage4NormalRules[] = {
        // チャプター1: 速度差のある砲列と車線を変える護衛。レーザーの後から波形列が迫る
        {11, 0, 41, 0, 60, 0, 104, -50, 32, 60}, // GunshipNormal
        {11, MirrorY, 41, 0, 60, 0, 104, 50, -32, 60}, // GunshipNormal
        {11, 0, 65, 23, 80, 7, 104, -47, 45, 60}, // PassReturn
        {11, 0, 41, 0, 320, 0, 104, 0, 0, 60}, // GunshipNormal
        {11, MirrorY, 1, 19, 358, 8, 104, 47, -46, 60}, // ArcNormal
        {11, 0, 42, 0, 560, 0, 104, -40, 61, 60}, // StraferNormal
        {11, 0, 58, 20, 665, 8, 104, -47, 51, 60}, // Slipstream
        {11, 0, 61, 10, 672, 8, 104, 47, -51, 60}, // Split
        {11, MirrorY, 61, 10, 672, 8, 119, 47, -51, 62}, // Split
        {11, MirrorY, 42, 0, 780, 0, 104, 40, -61, 60}, // StraferNormal
        {9, 0, 0, 0, 950, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 7, 14, 1015, 10, 104, -47, 27, 60}, // WaveNormal
        {11, 0, 41, 0, 1180, 0, 104, -60, 35, 60}, // GunshipNormal
        {11, MirrorY, 41, 0, 1180, 0, 104, 60, -35, 60}, // GunshipNormal
        {11, 0, 1, 14, 1280, 9, 104, -47, 59, 60}, // ArcNormal
        {11, MirrorY, 1, 14, 1288, 9, 104, 47, -59, 60}, // ArcNormal
        // チャプター2: レーザーの間で横移動する扇を抜け、爆撃機の散弾をかわす
        {9, 0, 0, 0, 20, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 65, 16, 145, 9, 104, -47, 55, 60}, // PassReturn
        {11, 0, 42, 0, 150, 0, 104, -30, 61, 60}, // StraferNormal
        {11, MirrorY, 17, 16, 153, 9, 104, 47, -55, 60}, // PincerNormal
        {11, MirrorY, 42, 0, 380, 0, 104, 30, -61, 60}, // StraferNormal
        {11, MirrorY, 58, 23, 428, 8, 104, 47, -45, 60}, // Slipstream
        {11, 0, 43, 0, 560, 0, 104, 0, 0, 60}, // BomberNormal
        {9, 0, 0, 0, 760, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 61, 11, 821, 8, 104, -47, 35, 60}, // Split
        {11, MirrorY, 61, 11, 821, 8, 119, -47, 35, 62}, // Split
        {11, 0, 41, 0, 1060, 0, 104, -50, 32, 60}, // GunshipNormal
        {11, MirrorY, 41, 0, 1060, 0, 104, 50, -32, 60}, // GunshipNormal
        {11, 0, 58, 17, 1200, 8, 104, -47, 51, 60}, // Slipstream
        {11, MirrorY, 58, 17, 1207, 8, 104, 47, -51, 60}, // Slipstream
        {3, 0, 0, 0, 1320, 0, 104, 0, 70, 40}, // StraightShooterEnemy
        // チャプター3: 爆撃機の散弾に反転アーク、ミサイル、車線を横切る扇が続く
        {11, 0, 43, 0, 60, 0, 104, -50, 32, 60}, // BomberNormal
        {11, MirrorY, 65, 22, 115, 8, 104, 47, -44, 60}, // PassReturn
        {11, MirrorY, 43, 0, 260, 0, 104, 50, -32, 60}, // BomberNormal
        {11, 0, 1, 16, 426, 8, 104, -47, 45, 60}, // ArcNormal
        {11, MirrorY, 1, 16, 433, 8, 104, 47, -45, 60}, // ArcNormal
        {11, 0, 42, 0, 620, 0, 104, -60, 61, 60}, // StraferNormal
        {11, MirrorY, 42, 0, 620, 0, 104, 60, -61, 60}, // StraferNormal
        {11, 0, 61, 8, 782, 10, 104, 47, -29, 60}, // Split
        {11, MirrorY, 61, 8, 782, 10, 121, 47, -29, 62}, // Split
        {8, 0, 0, 0, 820, 0, 46, -40, -59, 60}, // MissileShooterEnemy
        {8, 0, 0, 0, 900, 0, 46, 40, -59, 60}, // MissileShooterEnemy
        {9, 0, 0, 0, 1050, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 58, 15, 1140, 9, 104, -47, 55, 60}, // Slipstream
        {11, MirrorY, 58, 14, 1147, 8, 104, 47, -55, 60}, // Slipstream
        {11, 0, 41, 0, 1260, 0, 104, 0, 0, 60}, // GunshipNormal
        // チャプター4: 迎撃機の多重輪をくぐり、両脇の車線から護衛が扇を広げる
        {11, 0, 44, 0, 40, 0, 104, 0, 0, 60}, // InterceptorNormal
        {11, 0, 65, 12, 184, 9, 104, -47, 50, 60}, // PassReturn
        {11, MirrorY, 58, 12, 192, 9, 104, 47, -50, 60}, // Slipstream
        {11, MirrorY, 1, 20, 470, 8, 104, 47, -46, 60}, // ArcNormal
        {11, 0, 42, 0, 760, 0, 104, -50, 61, 60}, // StraferNormal
        {11, 0, 61, 10, 785, 7, 104, -47, 38, 60}, // Split
        {11, MirrorY, 61, 10, 785, 7, 118, -47, 38, 62}, // Split
        {11, MirrorY, 42, 0, 960, 0, 104, 50, -61, 60}, // StraferNormal
        {9, 0, 0, 0, 1150, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 17, 14, 1190, 10, 104, -47, 61, 60}, // PincerNormal
        {11, MirrorY, 17, 14, 1199, 10, 104, 47, -61, 60}, // PincerNormal
    };
    inline constexpr std::uint8_t Stage4NormalChapterFirstRule[] = {0, 16, 31, 46, 57};
    inline constexpr Sheet Stage4Normal {Stage4NormalRules, Stage4NormalChapterFirstRule, 1500, 4};
}
