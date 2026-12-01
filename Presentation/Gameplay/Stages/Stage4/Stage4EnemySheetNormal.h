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
        // チャプター1: 速さ違いの弾の列: 同じ向きに速さの違う弾が並ぶので、列の切れ目を見て横切る
        {11, 0, 41, 0, 60, 0, 104, -50, 32, 60}, // GunshipNormal
        {11, MirrorY, 41, 0, 60, 0, 104, 50, -32, 60}, // GunshipNormal
        {11, 0, 1, 5, 180, 14, 104, -60, 48, 60}, // ArcNormal
        {11, 0, 41, 0, 320, 0, 104, 0, 0, 60}, // GunshipNormal
        {11, MirrorY, 1, 5, 440, 14, 104, 60, -48, 60}, // ArcNormal
        {11, 0, 42, 0, 560, 0, 104, -40, 61, 60}, // StraferNormal
        {11, MirrorY, 42, 0, 780, 0, 104, 40, -61, 60}, // StraferNormal
        {9, 0, 0, 0, 950, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 7, 4, 1020, 20, 104, -40, 19, 60}, // WaveNormal
        {11, 0, 41, 0, 1180, 0, 104, -60, 35, 60}, // GunshipNormal
        {11, MirrorY, 41, 0, 1180, 0, 104, 60, -35, 60}, // GunshipNormal
        {11, 0, 17, 2, 1380, 16, 104, -70, 58, 60}, // PincerNormal
        {11, MirrorY, 17, 2, 1380, 16, 104, 70, -58, 60}, // PincerNormal
        // チャプター2: レーザーの間で: 上下を塞ぐレーザーの内側で、横向きの弾の壁をくぐる
        {9, 0, 0, 0, 20, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 42, 0, 150, 0, 104, -30, 61, 60}, // StraferNormal
        {11, 0, 17, 3, 260, 16, 104, -60, 58, 60}, // PincerNormal
        {11, MirrorY, 17, 3, 260, 16, 104, 60, -58, 60}, // PincerNormal
        {11, MirrorY, 42, 0, 380, 0, 104, 30, -61, 60}, // StraferNormal
        {11, 0, 43, 0, 560, 0, 104, 0, 0, 60}, // BomberNormal
        {9, 0, 0, 0, 760, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 1, 5, 880, 14, 104, -50, 48, 60}, // ArcNormal
        {11, 0, 41, 0, 1060, 0, 104, -50, 32, 60}, // GunshipNormal
        {11, MirrorY, 41, 0, 1060, 0, 104, 50, -32, 60}, // GunshipNormal
        {11, MirrorY, 7, 5, 1200, 20, 104, 40, -19, 60}, // WaveNormal
        {3, 0, 0, 0, 1320, 0, 104, 0, 70, 40}, // StraightShooterEnemy
        // チャプター3: 爆撃機の弾幕: ゆっくり進む爆撃機の重ね撃ちを、機銃ヘリの壁と一緒に避ける
        {11, 0, 43, 0, 60, 0, 104, -50, 32, 60}, // BomberNormal
        {11, MirrorY, 43, 0, 260, 0, 104, 50, -32, 60}, // BomberNormal
        {11, 0, 1, 5, 420, 14, 104, -60, 51, 60}, // ArcNormal
        {11, 0, 42, 0, 620, 0, 104, -60, 61, 60}, // StraferNormal
        {11, MirrorY, 42, 0, 620, 0, 104, 60, -61, 60}, // StraferNormal
        {8, 0, 0, 0, 820, 0, 46, -40, -59, 60}, // MissileShooterEnemy
        {8, 0, 0, 0, 900, 0, 46, 40, -59, 60}, // MissileShooterEnemy
        {9, 0, 0, 0, 1050, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 17, 3, 1150, 16, 104, -60, 58, 60}, // PincerNormal
        {11, MirrorY, 17, 3, 1150, 16, 104, 60, -58, 60}, // PincerNormal
        {11, 0, 41, 0, 1260, 0, 104, 0, 0, 60}, // GunshipNormal
        // チャプター4: 中型機「迎撃機」: 速さ違いの三重の回転弾、重ねた扇、ゆっくり回る大きな輪
        {11, 0, 44, 0, 40, 0, 104, 0, 0, 60}, // InterceptorNormal
        {11, 0, 1, 4, 450, 16, 104, -60, 51, 60}, // ArcNormal
        {11, MirrorY, 1, 4, 600, 16, 104, 60, -51, 60}, // ArcNormal
        {11, 0, 42, 0, 760, 0, 104, -50, 61, 60}, // StraferNormal
        {11, MirrorY, 42, 0, 960, 0, 104, 50, -61, 60}, // StraferNormal
        {9, 0, 0, 0, 1150, 0, 45, -45, 0, 60}, // LinkedLaserEnemy
        {11, 0, 17, 3, 1300, 16, 104, -70, 58, 60}, // PincerNormal
        {11, MirrorY, 17, 3, 1300, 16, 104, 70, -58, 60}, // PincerNormal
    };
    inline constexpr std::uint8_t Stage4NormalChapterFirstRule[] = {0, 13, 25, 36, 44};
    inline constexpr Sheet Stage4Normal {Stage4NormalRules, Stage4NormalChapterFirstRule, 1500, 4};
}
