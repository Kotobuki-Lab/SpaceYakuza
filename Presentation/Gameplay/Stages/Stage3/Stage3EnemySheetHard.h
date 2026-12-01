#pragma once

// 自動生成ファイル: 直接編集せず Stage3EnemySheetHard.json を Tools/StageEditor.html で編集すること

#include "../Common/StageDefinition.h"

/**
 * @brief HARD用のStage3敵出現シート
 *
 * Ruleは { 敵構成種別, フラグ, スクリプト番号, 出現回数, 開始フレーム, 出現間隔,
 * 2D出現X(1/40), レール出現X(1/100), 出現Y(1/64), レール出現Z } の順で指定する
 */
namespace SpawnSheet {
    inline constexpr Rule Stage3HardRules[] = {
        // チャプター1: 海鳥の突撃: 止まった瞬間の自機の位置へ突っ込むので、狙われたら横へ逃げる
        {11, 0, 33, 3, 60, 20, 104, -50, 45, 60}, // GullHard
        {11, MirrorY, 33, 3, 60, 20, 104, 50, -45, 60}, // GullHard
        {11, 0, 33, 3, 320, 16, 104, -70, 58, 60}, // GullHard
        {11, MirrorY, 33, 3, 320, 16, 104, 70, -58, 60}, // GullHard
        {7, 0, 0, 0, 480, 0, 45, -28, 96, 60}, // DiveRusherEnemy
        {11, 0, 33, 5, 640, 14, 104, 0, 0, 60}, // GullHard
        {8, 0, 0, 0, 860, 0, 46, 40, -59, 60}, // MissileShooterEnemy
        {11, 0, 33, 2, 950, 20, 104, -60, 38, 60}, // GullHard
        {11, MirrorY, 33, 2, 950, 20, 104, 60, -38, 60}, // GullHard
        // チャプター2: 漂う回転砲: 上下の2機は逆回り。回転の隙間を追いかけて動く
        {11, 0, 34, 0, 60, 0, 104, -50, 35, 60}, // SpinnerHard
        {11, MirrorY, 34, 0, 200, 0, 104, 50, -35, 60}, // SpinnerHard
        {11, 0, 33, 4, 480, 18, 104, -40, 51, 60}, // GullHard
        {11, 0, 34, 0, 650, 0, 104, 0, 0, 60}, // SpinnerHard
        {11, 0, 35, 3, 900, 30, 104, 30, -90, 60}, // SeaRiseHard
        // チャプター3: 海からの浮上と突撃: 下から浮かぶ敵と上から突っ込む海鳥に挟まれる
        {11, 0, 35, 4, 40, 25, 104, -40, -90, 60}, // SeaRiseHard
        {11, 0, 33, 2, 320, 18, 104, -60, 51, 60}, // GullHard
        {11, MirrorY, 33, 2, 320, 18, 104, 60, -51, 60}, // GullHard
        {4, 0, 0, 0, 500, 0, 104, 0, -45, 60}, // ArmoredEnemy
        {11, 0, 35, 4, 700, 25, 104, 40, -90, 60}, // SeaRiseHard
        {11, 0, 34, 0, 920, 0, 104, -50, 38, 60}, // SpinnerHard
        {11, MirrorY, 34, 0, 920, 0, 104, 50, -38, 60}, // SpinnerHard
        // チャプター4: 中型機「渦潮」: 二重の回転弾、自機狙いの扇、ゆっくり回る密な輪
        {11, 0, 36, 0, 40, 0, 104, 0, 0, 60}, // MaelstromHard
        {11, 0, 35, 3, 520, 30, 104, 50, -90, 60}, // SeaRiseHard
        {11, 0, 33, 2, 840, 20, 104, -70, 58, 60}, // GullHard
        {11, MirrorY, 33, 2, 840, 20, 104, 70, -58, 60}, // GullHard
        // チャプター5: 総仕上げ: 交互に逆回りする3機の回転砲の中を、海鳥と浮上する敵が抜けてくる
        {11, 0, 34, 0, 40, 0, 104, -60, 48, 60}, // SpinnerHard
        {11, MirrorY, 34, 0, 40, 0, 104, 0, 0, 60}, // SpinnerHard
        {11, 0, 34, 0, 40, 0, 104, 60, -48, 60}, // SpinnerHard
        {11, 0, 33, 3, 420, 20, 104, -70, 58, 60}, // GullHard
        {11, MirrorY, 33, 3, 420, 20, 104, 70, -58, 60}, // GullHard
        {11, 0, 35, 4, 700, 25, 104, 0, -90, 60}, // SeaRiseHard
        {8, 0, 0, 0, 900, 0, 46, -40, -59, 60}, // MissileShooterEnemy
        {11, 0, 33, 2, 980, 18, 104, -50, 45, 60}, // GullHard
        {11, MirrorY, 33, 2, 980, 18, 104, 50, -45, 60}, // GullHard
    };
    inline constexpr std::uint8_t Stage3HardChapterFirstRule[] = {0, 9, 14, 21, 25, 34};
    inline constexpr Sheet Stage3Hard {Stage3HardRules, Stage3HardChapterFirstRule, 1200, 5};
}
