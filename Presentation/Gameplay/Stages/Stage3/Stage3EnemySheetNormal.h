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
        // チャプター1: 海鳥の突撃: 止まった瞬間の自機の位置へ突っ込むので、狙われたら横へ逃げる
        {11, 0, 29, 3, 60, 20, 104, -50, 45, 60}, // GullNormal
        {11, MirrorY, 29, 3, 60, 20, 104, 50, -45, 60}, // GullNormal
        {11, 0, 29, 3, 320, 16, 104, -70, 58, 60}, // GullNormal
        {11, MirrorY, 29, 3, 320, 16, 104, 70, -58, 60}, // GullNormal
        {7, 0, 0, 0, 480, 0, 45, -28, 96, 60}, // DiveRusherEnemy
        {11, 0, 29, 5, 640, 14, 104, 0, 0, 60}, // GullNormal
        {8, 0, 0, 0, 860, 0, 46, 40, -59, 60}, // MissileShooterEnemy
        {11, 0, 29, 2, 950, 20, 104, -60, 38, 60}, // GullNormal
        {11, MirrorY, 29, 2, 950, 20, 104, 60, -38, 60}, // GullNormal
        // チャプター2: 漂う回転砲: 上下の2機は逆回り。回転の隙間を追いかけて動く
        {11, 0, 30, 0, 60, 0, 104, -50, 35, 60}, // SpinnerNormal
        {11, MirrorY, 30, 0, 200, 0, 104, 50, -35, 60}, // SpinnerNormal
        {11, 0, 29, 4, 480, 18, 104, -40, 51, 60}, // GullNormal
        {11, 0, 30, 0, 650, 0, 104, 0, 0, 60}, // SpinnerNormal
        {11, 0, 31, 3, 900, 30, 104, 30, -90, 60}, // SeaRiseNormal
        // チャプター3: 海からの浮上と突撃: 下から浮かぶ敵と上から突っ込む海鳥に挟まれる
        {11, 0, 31, 4, 40, 25, 104, -40, -90, 60}, // SeaRiseNormal
        {11, 0, 29, 2, 320, 18, 104, -60, 51, 60}, // GullNormal
        {11, MirrorY, 29, 2, 320, 18, 104, 60, -51, 60}, // GullNormal
        {4, 0, 0, 0, 500, 0, 104, 0, -45, 60}, // ArmoredEnemy
        {11, 0, 31, 4, 700, 25, 104, 40, -90, 60}, // SeaRiseNormal
        {11, 0, 30, 0, 920, 0, 104, -50, 38, 60}, // SpinnerNormal
        {11, MirrorY, 30, 0, 920, 0, 104, 50, -38, 60}, // SpinnerNormal
        // チャプター4: 中型機「渦潮」: 二重の回転弾、自機狙いの扇、ゆっくり回る密な輪
        {11, 0, 32, 0, 40, 0, 104, 0, 0, 60}, // MaelstromNormal
        {11, 0, 31, 3, 520, 30, 104, 50, -90, 60}, // SeaRiseNormal
        {11, 0, 29, 2, 840, 20, 104, -70, 58, 60}, // GullNormal
        {11, MirrorY, 29, 2, 840, 20, 104, 70, -58, 60}, // GullNormal
    };
    inline constexpr std::uint8_t Stage3NormalChapterFirstRule[] = {0, 9, 14, 21, 25};
    inline constexpr Sheet Stage3Normal {Stage3NormalRules, Stage3NormalChapterFirstRule, 1200, 4};
}
