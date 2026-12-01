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
        // チャプター1: 総力戦の始まり: これまでの敵が順に現れ、避け方を次々に切り替える
        {11, 0, 0, 4, 60, 14, 104, -50, 48, 60}, // ArcEasy
        {11, MirrorY, 0, 4, 60, 14, 104, 50, -48, 60}, // ArcEasy
        {11, 0, 49, 0, 280, 0, 104, -50, 32, 60}, // SentinelEasy
        {11, 0, 25, 2, 620, 20, 104, -60, 51, 60}, // GullEasy
        {11, MirrorY, 25, 2, 620, 20, 104, 60, -51, 60}, // GullEasy
        {11, 0, 13, 3, 860, 16, 104, -60, 58, 60}, // PincerEasy
        {11, MirrorY, 13, 3, 860, 16, 104, 60, -58, 60}, // PincerEasy
        {9, 0, 0, 0, 1060, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 6, 4, 1180, 20, 104, -40, 19, 60}, // WaveEasy
        {11, 0, 0, 4, 1600, 12, 104, -60, 48, 60}, // ArcEasy
        {11, MirrorY, 0, 4, 1600, 12, 104, 60, -48, 60}, // ArcEasy
        // チャプター2: 嵐の中の重ね撃ち: 速さ違いの列、横向きの壁、海から浮かぶ敵が重なる
        {11, 0, 37, 0, 60, 0, 104, -50, 32, 60}, // GunshipEasy
        {11, MirrorY, 37, 0, 60, 0, 104, 50, -32, 60}, // GunshipEasy
        {11, 0, 0, 4, 180, 14, 104, -60, 48, 60}, // ArcEasy
        {11, MirrorY, 0, 4, 180, 14, 104, 60, -48, 60}, // ArcEasy
        {11, 0, 38, 0, 320, 0, 104, -40, 61, 60}, // StraferEasy
        {11, MirrorY, 38, 0, 500, 0, 104, 40, -61, 60}, // StraferEasy
        {11, 0, 49, 0, 700, 0, 104, 0, 0, 60}, // SentinelEasy
        {11, 0, 27, 3, 900, 25, 104, 40, -90, 60}, // SeaRiseEasy
        {7, 0, 0, 0, 1250, 0, 64, 0, -64, 40}, // DiveRusherEnemy
        {11, 0, 13, 3, 1400, 16, 104, -70, 58, 60}, // PincerEasy
        {11, MirrorY, 13, 3, 1400, 16, 104, 70, -58, 60}, // PincerEasy
        // チャプター3: TAYAMA浮上: 中型機「番人」の後、逆回りの回転砲と番兵の挟み撃ち
        {11, 0, 50, 0, 40, 0, 104, 0, 0, 60}, // WardenEasy
        {11, 0, 0, 3, 760, 16, 104, -60, 51, 60}, // ArcEasy
        {11, MirrorY, 0, 3, 760, 16, 104, 60, -51, 60}, // ArcEasy
        {11, 0, 25, 2, 1020, 20, 104, -70, 54, 60}, // GullEasy
        {11, MirrorY, 25, 2, 1020, 20, 104, 70, -54, 60}, // GullEasy
        {11, 0, 26, 0, 1240, 0, 104, -50, 35, 60}, // SpinnerEasy
        {11, 0, 13, 3, 1340, 16, 104, -60, 58, 60}, // PincerEasy
        {11, MirrorY, 13, 3, 1340, 16, 104, 60, -58, 60}, // PincerEasy
        {8, 0, 0, 0, 1400, 0, 64, 80, -102, 60}, // MissileShooterEnemy
    };
    inline constexpr std::uint8_t Stage5EasyChapterFirstRule[] = {0, 11, 22, 31};
    inline constexpr Sheet Stage5Easy {Stage5EasyRules, Stage5EasyChapterFirstRule, 1800, 3};
}
