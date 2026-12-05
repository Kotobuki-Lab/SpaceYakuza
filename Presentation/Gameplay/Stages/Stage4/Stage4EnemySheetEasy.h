#pragma once

// 自動生成ファイル: 直接編集せず Stage4EnemySheetEasy.json を Tools/StageEditor.html で編集すること

#include "../Common/StageDefinition.h"

/**
 * @brief EASY用のStage4敵出現シート
 *
 * Ruleは { 敵構成種別, フラグ, スクリプト番号, 出現回数, 開始フレーム, 出現間隔,
 * 2D出現X(1/40), レール出現X(1/100), 出現Y(1/64), レール出現Z } の順で指定する
 */
namespace SpawnSheet {
    inline constexpr Rule Stage4EasyRules[] = {
        // チャプター1: 速度差のある砲列と車線を変える護衛。レーザーの後から波形列が迫る
        {11, 0, 37, 0, 60, 0, 104, -50, 32, 60}, // GunshipEasy
        {11, MirrorY, 37, 0, 60, 0, 104, 50, -32, 60}, // GunshipEasy
        {11, 0, 65, 16, 80, 8, 104, -47, 45, 60}, // PassReturn
        {11, 0, 37, 0, 320, 0, 104, 0, 0, 60}, // GunshipEasy
        {11, MirrorY, 0, 11, 358, 9, 104, 47, -46, 60}, // ArcEasy
        {11, 0, 38, 0, 560, 0, 104, -40, 61, 60}, // StraferEasy
        {11, 0, 58, 17, 665, 10, 104, -47, 51, 60}, // Slipstream
        {11, 0, 61, 9, 672, 10, 104, 47, -51, 60}, // Split
        {11, MirrorY, 61, 8, 672, 10, 121, 47, -51, 62}, // Split
        {11, MirrorY, 38, 0, 780, 0, 104, 40, -61, 60}, // StraferEasy
        {9, 0, 0, 0, 950, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 6, 10, 1015, 11, 104, -47, 27, 60}, // WaveEasy
        {11, 0, 37, 0, 1180, 0, 104, -60, 35, 60}, // GunshipEasy
        {11, MirrorY, 37, 0, 1180, 0, 104, 60, -35, 60}, // GunshipEasy
        {11, 0, 0, 9, 1280, 11, 104, -47, 59, 60}, // ArcEasy
        {11, MirrorY, 0, 8, 1288, 10, 104, 47, -59, 60}, // ArcEasy
        // チャプター2: レーザーの間で横移動する扇を抜け、爆撃機の散弾をかわす
        {9, 0, 0, 0, 20, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 65, 11, 145, 11, 104, -47, 55, 60}, // PassReturn
        {11, 0, 38, 0, 150, 0, 104, -30, 61, 60}, // StraferEasy
        {11, MirrorY, 13, 9, 153, 11, 104, 47, -55, 60}, // PincerEasy
        {11, MirrorY, 38, 0, 380, 0, 104, 30, -61, 60}, // StraferEasy
        {11, MirrorY, 58, 16, 428, 9, 104, 47, -45, 60}, // Slipstream
        {11, 0, 39, 0, 560, 0, 104, 0, 0, 60}, // BomberEasy
        {11, 0, 61, 8, 821, 9, 104, -47, 35, 60}, // Split
        {11, MirrorY, 61, 8, 821, 9, 120, -47, 35, 62}, // Split
        {11, 0, 37, 0, 1060, 0, 104, -50, 32, 60}, // GunshipEasy
        {11, MirrorY, 37, 0, 1060, 0, 104, 50, -32, 60}, // GunshipEasy
        {11, 0, 58, 13, 1200, 9, 104, -47, 51, 60}, // Slipstream
        {11, MirrorY, 58, 12, 1207, 10, 104, 47, -51, 60}, // Slipstream
        // チャプター3: 迎撃機の多重輪をくぐり、両脇の車線から護衛が扇を広げる
        {11, 0, 40, 0, 40, 0, 104, 0, 0, 60}, // InterceptorEasy
        {11, 0, 65, 8, 184, 10, 104, -47, 50, 60}, // PassReturn
        {11, MirrorY, 58, 8, 192, 10, 104, 47, -50, 60}, // Slipstream
        {11, MirrorY, 0, 13, 470, 9, 104, 47, -46, 60}, // ArcEasy
        {11, 0, 38, 0, 760, 0, 104, -50, 61, 60}, // StraferEasy
        {11, 0, 61, 6, 785, 9, 104, -47, 38, 60}, // Split
        {11, MirrorY, 61, 6, 785, 9, 120, -47, 38, 62}, // Split
        {11, MirrorY, 38, 0, 960, 0, 104, 50, -61, 60}, // StraferEasy
        {9, 0, 0, 0, 1150, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 13, 11, 1190, 11, 104, -47, 61, 60}, // PincerEasy
        {11, MirrorY, 13, 9, 1199, 12, 104, 47, -61, 60}, // PincerEasy
    };
    inline constexpr std::uint8_t Stage4EasyChapterFirstRule[] = {0, 16, 29, 40};
    inline constexpr Sheet Stage4Easy {Stage4EasyRules, Stage4EasyChapterFirstRule, 1500, 3};
}
