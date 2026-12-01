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
        // チャプター1: 速さ違いの弾の列: 同じ向きに速さの違う弾が並ぶので、列の切れ目を見て横切る
        {11, 0, 45, 0, 60, 0, 104, -50, 32, 60}, // GunshipHard
        {11, MirrorY, 45, 0, 60, 0, 104, 50, -32, 60}, // GunshipHard
        {11, 0, 2, 5, 180, 14, 104, -60, 48, 60}, // ArcHard
        {11, 0, 45, 0, 320, 0, 104, 0, 0, 60}, // GunshipHard
        {11, MirrorY, 2, 5, 440, 14, 104, 60, -48, 60}, // ArcHard
        {11, 0, 46, 0, 560, 0, 104, -40, 61, 60}, // StraferHard
        {11, MirrorY, 46, 0, 780, 0, 104, 40, -61, 60}, // StraferHard
        {9, 0, 0, 0, 950, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 8, 4, 1020, 20, 104, -40, 19, 60}, // WaveHard
        {11, 0, 45, 0, 1180, 0, 104, -60, 35, 60}, // GunshipHard
        {11, MirrorY, 45, 0, 1180, 0, 104, 60, -35, 60}, // GunshipHard
        {11, 0, 21, 2, 1380, 16, 104, -70, 58, 60}, // PincerHard
        {11, MirrorY, 21, 2, 1380, 16, 104, 70, -58, 60}, // PincerHard
        // チャプター2: レーザーの間で: 上下を塞ぐレーザーの内側で、横向きの弾の壁をくぐる
        {9, 0, 0, 0, 20, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 46, 0, 150, 0, 104, -30, 61, 60}, // StraferHard
        {11, 0, 21, 3, 260, 16, 104, -60, 58, 60}, // PincerHard
        {11, MirrorY, 21, 3, 260, 16, 104, 60, -58, 60}, // PincerHard
        {11, MirrorY, 46, 0, 380, 0, 104, 30, -61, 60}, // StraferHard
        {11, 0, 47, 0, 560, 0, 104, 0, 0, 60}, // BomberHard
        {9, 0, 0, 0, 760, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 2, 5, 880, 14, 104, -50, 48, 60}, // ArcHard
        {11, 0, 45, 0, 1060, 0, 104, -50, 32, 60}, // GunshipHard
        {11, MirrorY, 45, 0, 1060, 0, 104, 50, -32, 60}, // GunshipHard
        {11, MirrorY, 8, 5, 1200, 20, 104, 40, -19, 60}, // WaveHard
        {3, 0, 0, 0, 1320, 0, 104, 0, 70, 40}, // StraightShooterEnemy
        // チャプター3: 爆撃機の弾幕: ゆっくり進む爆撃機の重ね撃ちを、機銃ヘリの壁と一緒に避ける
        {11, 0, 47, 0, 60, 0, 104, -50, 32, 60}, // BomberHard
        {11, MirrorY, 47, 0, 260, 0, 104, 50, -32, 60}, // BomberHard
        {11, 0, 2, 5, 420, 14, 104, -60, 51, 60}, // ArcHard
        {11, 0, 46, 0, 620, 0, 104, -60, 61, 60}, // StraferHard
        {11, MirrorY, 46, 0, 620, 0, 104, 60, -61, 60}, // StraferHard
        {8, 0, 0, 0, 820, 0, 46, -40, -59, 60}, // MissileShooterEnemy
        {8, 0, 0, 0, 900, 0, 46, 40, -59, 60}, // MissileShooterEnemy
        {9, 0, 0, 0, 1050, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 21, 3, 1150, 16, 104, -60, 58, 60}, // PincerHard
        {11, MirrorY, 21, 3, 1150, 16, 104, 60, -58, 60}, // PincerHard
        {11, 0, 45, 0, 1260, 0, 104, 0, 0, 60}, // GunshipHard
        // チャプター4: 中型機「迎撃機」: 速さ違いの三重の回転弾、重ねた扇、ゆっくり回る大きな輪
        {11, 0, 48, 0, 40, 0, 104, 0, 0, 60}, // InterceptorHard
        {11, 0, 2, 4, 450, 16, 104, -60, 51, 60}, // ArcHard
        {11, MirrorY, 2, 4, 600, 16, 104, 60, -51, 60}, // ArcHard
        {11, 0, 46, 0, 760, 0, 104, -50, 61, 60}, // StraferHard
        {11, MirrorY, 46, 0, 960, 0, 104, 50, -61, 60}, // StraferHard
        {9, 0, 0, 0, 1150, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 21, 3, 1300, 16, 104, -70, 58, 60}, // PincerHard
        {11, MirrorY, 21, 3, 1300, 16, 104, 70, -58, 60}, // PincerHard
        // チャプター5: 総仕上げ: レーザーの内側で、爆撃機2機と機銃ヘリの壁に挟まれる
        {9, 0, 0, 0, 20, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 47, 0, 120, 0, 104, -50, 29, 60}, // BomberHard
        {11, MirrorY, 47, 0, 120, 0, 104, 50, -29, 60}, // BomberHard
        {11, 0, 2, 5, 340, 14, 104, -60, 51, 60}, // ArcHard
        {11, 0, 46, 0, 520, 0, 104, -30, 61, 60}, // StraferHard
        {11, MirrorY, 46, 0, 700, 0, 104, 30, -61, 60}, // StraferHard
        {9, 0, 0, 0, 900, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 45, 0, 1050, 0, 104, -60, 35, 60}, // GunshipHard
        {11, MirrorY, 45, 0, 1050, 0, 104, 60, -35, 60}, // GunshipHard
        {7, 0, 0, 0, 1250, 0, 64, 0, 70, 40}, // DiveRusherEnemy
    };
    inline constexpr std::uint8_t Stage4HardChapterFirstRule[] = {0, 13, 25, 36, 44, 54};
    inline constexpr Sheet Stage4Hard {Stage4HardRules, Stage4HardChapterFirstRule, 1500, 5};
}
