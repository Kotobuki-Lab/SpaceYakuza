#pragma once

// 自動生成ファイル: 直接編集せず Stage3EnemySheetNormal.json を Tools/StageEditor.html で編集すること

#include "../Common/StageDefinition.h"

/**
 * @brief NORMAL用のStage3敵出現シート
 *
 * Ruleは { 敵構成種別, フラグ, スクリプト番号, 出現回数, 開始フレーム, 出現間隔,
 * 2D出現X(1/40), レール出現X(1/100), 出現Y(1/64), レール出現Z } の順で指定する
 */
namespace SpawnSheet {
    inline constexpr Rule Stage3NormalRules[] = {
        // チャプター1: 海鳥の突撃と交互に、水面の列が角度をずらした二重の曲射を残す
        {11, 0, 64, 11, 42, 8, 104, -47, 58, 60}, // Snake
        {11, MirrorY, 29, 11, 52, 8, 104, 47, -58, 60}, // GullNormal
        {11, MirrorY, 57, 18, 280, 6, 104, 47, -49, 60}, // Wake
        {7, 0, 0, 0, 480, 0, 45, -28, 96, 60}, // DiveRusherEnemy
        {11, 0, 63, 9, 584, 7, 104, -47, 54, 60}, // Loop
        {11, MirrorY, 29, 9, 594, 7, 104, 47, -54, 60}, // GullNormal
        {8, 0, 0, 0, 860, 0, 46, 40, -59, 60}, // MissileShooterEnemy
        {11, 0, 57, 21, 910, 7, 104, -47, 45, 60}, // Wake
        {11, MirrorY, 57, 21, 919, 7, 104, 47, -45, 60}, // Wake
        // チャプター2: 回転砲の軸を避け、突撃の後に左右から迫る曲射の輪をくぐる
        {11, 0, 30, 0, 60, 0, 104, -50, 35, 60}, // SpinnerNormal
        {11, MirrorY, 64, 20, 174, 8, 104, 47, -50, 60}, // Snake
        {11, MirrorY, 30, 0, 200, 0, 104, 50, -35, 60}, // SpinnerNormal
        {11, 0, 29, 15, 501, 11, 104, -47, 51, 60}, // GullNormal
        {11, 0, 30, 0, 650, 0, 104, 0, 0, 60}, // SpinnerNormal
        {11, 0, 63, 11, 840, 12, 104, -47, 47, 60}, // Loop
        {11, MirrorY, 57, 9, 851, 13, 104, 47, -47, 60}, // Wake
        {11, 0, 31, 5, 900, 18, 104, 30, -90, 60}, // SeaRiseNormal
        // チャプター3: 浮上機が散弾を噴き、海鳥と曲射の護衛が上下から横切る
        {11, 0, 31, 6, 40, 17, 104, -40, -90, 60}, // SeaRiseNormal
        {11, 0, 64, 18, 176, 13, 104, -47, 58, 60}, // Snake
        {11, 0, 57, 15, 435, 9, 104, -47, 46, 60}, // Wake
        {11, MirrorY, 63, 15, 443, 9, 104, 47, -46, 60}, // Loop
        {4, 0, 0, 0, 500, 0, 104, 0, -45, 60}, // ArmoredEnemy
        {11, 0, 31, 6, 700, 17, 104, 40, -90, 60}, // SeaRiseNormal
        {11, 0, 29, 22, 814, 11, 104, -47, 54, 60}, // GullNormal
        {11, 0, 30, 0, 920, 0, 104, -50, 38, 60}, // SpinnerNormal
        {11, MirrorY, 30, 0, 920, 0, 104, 50, -38, 60}, // SpinnerNormal
        // チャプター4: 渦潮の二重輪をくぐり、曲がる護衛の輪と浮上機の散弾をかわす
        {11, 0, 32, 0, 40, 0, 104, 0, 0, 60}, // MaelstromNormal
        {11, MirrorY, 64, 15, 166, 10, 104, 47, -48, 60}, // Snake
        {11, 0, 31, 5, 520, 18, 104, 50, -90, 60}, // SeaRiseNormal
        {11, 0, 29, 9, 590, 13, 104, -47, 56, 60}, // GullNormal
        {11, MirrorY, 63, 9, 601, 13, 104, 47, -56, 60}, // Loop
        {11, 0, 57, 15, 904, 9, 104, -47, 36, 60}, // Wake
    };
    inline constexpr std::uint8_t Stage3NormalChapterFirstRule[] = {0, 9, 17, 26, 32};
    inline constexpr Sheet Stage3Normal {Stage3NormalRules, Stage3NormalChapterFirstRule, 1200, 4};
}
