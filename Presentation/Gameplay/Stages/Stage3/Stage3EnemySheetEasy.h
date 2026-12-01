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
        // チャプター1: 海鳥の突撃: 止まった瞬間の自機の位置へ突っ込むので、狙われたら横へ逃げる
        {11, 0, 25, 3, 60, 20, 104, -50, 45, 60}, // GullEasy
        {11, MirrorY, 25, 3, 60, 20, 104, 50, -45, 60}, // GullEasy
        {11, 0, 25, 3, 320, 16, 104, -70, 58, 60}, // GullEasy
        {11, MirrorY, 25, 3, 320, 16, 104, 70, -58, 60}, // GullEasy
        {7, 0, 0, 0, 480, 0, 45, -28, 96, 60}, // DiveRusherEnemy
        {11, 0, 25, 3, 640, 14, 104, 0, 0, 60}, // GullEasy
        {8, 0, 0, 0, 860, 0, 46, 40, -59, 60}, // MissileShooterEnemy
        {11, 0, 25, 2, 950, 20, 104, -60, 38, 60}, // GullEasy
        {11, MirrorY, 25, 2, 950, 20, 104, 60, -38, 60}, // GullEasy
        // チャプター2: 漂う回転砲: 上下の2機は逆回り。回転の隙間を追いかけて動く
        {11, 0, 26, 0, 60, 0, 104, -50, 35, 60}, // SpinnerEasy
        {11, 0, 25, 4, 480, 18, 104, -40, 51, 60}, // GullEasy
        {11, 0, 26, 0, 650, 0, 104, 0, 0, 60}, // SpinnerEasy
        {11, 0, 27, 3, 900, 30, 104, 30, -90, 60}, // SeaRiseEasy
        // チャプター3: 中型機「渦潮」: 二重の回転弾、自機狙いの扇、ゆっくり回る密な輪
        {11, 0, 28, 0, 40, 0, 104, 0, 0, 60}, // MaelstromEasy
        {11, 0, 27, 3, 520, 30, 104, 50, -90, 60}, // SeaRiseEasy
        {11, 0, 25, 2, 840, 20, 104, -70, 58, 60}, // GullEasy
        {11, MirrorY, 25, 2, 840, 20, 104, 70, -58, 60}, // GullEasy
    };
    inline constexpr std::uint8_t Stage3EasyChapterFirstRule[] = {0, 9, 13, 17};
    inline constexpr Sheet Stage3Easy {Stage3EasyRules, Stage3EasyChapterFirstRule, 1200, 3};
}
