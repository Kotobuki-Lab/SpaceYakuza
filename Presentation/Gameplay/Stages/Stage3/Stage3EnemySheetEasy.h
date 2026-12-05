#pragma once

// 自動生成ファイル: 直接編集せず Stage3EnemySheetEasy.json を Tools/StageEditor.html で編集すること

#include "../Common/StageDefinition.h"

/**
 * @brief EASY用のStage3敵出現シート
 *
 * Ruleは { 敵構成種別, フラグ, スクリプト番号, 出現回数, 開始フレーム, 出現間隔,
 * 2D出現X(1/40), レール出現X(1/100), 出現Y(1/64), レール出現Z } の順で指定する
 */
namespace SpawnSheet {
    inline constexpr Rule Stage3EasyRules[] = {
        // チャプター1: 海鳥の突撃と交互に、水面の列が角度をずらした二重の曲射を残す
        {11, 0, 64, 12, 42, 14, 104, -47, 58, 60}, // Snake
        {11, MirrorY, 25, 12, 52, 14, 104, 47, -58, 60}, // GullEasy
        {11, MirrorY, 57, 12, 280, 11, 104, 47, -49, 60}, // Wake
        {7, 0, 0, 0, 480, 0, 45, -28, 96, 60}, // DiveRusherEnemy
        {11, 0, 63, 9, 584, 13, 104, -47, 54, 60}, // Loop
        {11, MirrorY, 25, 8, 594, 12, 104, 47, -54, 60}, // GullEasy
        {8, 0, 0, 0, 860, 0, 46, 40, -59, 60}, // MissileShooterEnemy
        {11, 0, 57, 11, 910, 11, 104, -47, 45, 60}, // Wake
        {11, MirrorY, 57, 11, 919, 11, 104, 47, -45, 60}, // Wake
        // チャプター2: 回転砲の軸を避け、突撃の後に左右から迫る曲射の輪をくぐる
        {11, 0, 26, 0, 60, 0, 104, -50, 35, 60}, // SpinnerEasy
        {11, MirrorY, 64, 15, 174, 10, 104, 47, -50, 60}, // Snake
        {11, 0, 25, 11, 501, 13, 104, -47, 51, 60}, // GullEasy
        {11, 0, 26, 0, 650, 0, 104, 0, 0, 60}, // SpinnerEasy
        {11, 0, 63, 8, 840, 14, 104, -47, 47, 60}, // Loop
        {11, MirrorY, 57, 8, 851, 14, 104, 47, -47, 60}, // Wake
        {11, 0, 27, 4, 900, 22, 104, 30, -90, 60}, // SeaRiseEasy
        // チャプター3: 渦潮の二重輪をくぐり、曲がる護衛の輪と浮上機の散弾をかわす
        {11, 0, 28, 0, 40, 0, 104, 0, 0, 60}, // MaelstromEasy
        {11, MirrorY, 64, 11, 166, 11, 104, 47, -48, 60}, // Snake
        {11, 0, 27, 4, 520, 22, 104, 50, -90, 60}, // SeaRiseEasy
        {11, 0, 25, 8, 590, 14, 104, -47, 56, 60}, // GullEasy
        {11, MirrorY, 63, 8, 601, 14, 104, 47, -56, 60}, // Loop
        {11, 0, 57, 9, 904, 11, 104, -47, 36, 60}, // Wake
    };
    inline constexpr std::uint8_t Stage3EasyChapterFirstRule[] = {0, 9, 16, 22};
    inline constexpr Sheet Stage3Easy {Stage3EasyRules, Stage3EasyChapterFirstRule, 1200, 3};
}
