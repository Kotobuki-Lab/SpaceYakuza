#pragma once

#include <algorithm>
#include <cstdint>

#include "../../GameplayRandom.h"
#include "../../SideScrollingShooterEnemies.h"

/** @brief Tools/StageSheetGenerator.js が出力する敵出現シートのデータ */
namespace SpawnSheet {
    /** @brief 出現規則のフラグ */
    enum Flag : std::uint8_t {
        RandomPosition = 1, // 出現のたびにYとレールXを乱数で決める
        MirrorY = 2         // Yと行動スクリプトの上下を反転する
    };

    /** @brief 出現規則1件。Floppy版の容量のため位置は固定小数点で12バイトに詰める */
    struct Rule {
        std::uint8_t enemyType;
        std::uint8_t flags;
        std::uint8_t scriptId;
        std::uint8_t count;         // 出現回数。0ならチャプター終了まで繰り返す
        std::uint16_t firstFrame;   // チャプター開始から最初に出すまでのフレーム数
        std::uint16_t interval;     // 出現間隔。0なら1回だけ出す
        std::int8_t sideX;          // 2Dの出現X（1/40単位）
        std::int8_t railX;          // 3Dの出現X（1/100単位）
        std::int8_t y;              // 出現Y（1/64単位）
        std::uint8_t railZ;         // 3Dの出現奥行き
    };
    static_assert(sizeof(Rule) == 12, "Ruleのサイズはファイルサイズに影響する");

    /** @brief 1難易度分のシート */
    struct Sheet {
        const Rule* rules;
        const std::uint8_t* chapterFirstRule; // チャプターごとの先頭規則番号（末尾に規則総数を置く）
        std::uint16_t chapterLength;
        std::uint8_t chapterCount;
    };
}

/**
 * @brief ステージごとの敵出現と弾幕を定義する基底クラス
 */
class SideScrollingShooter::Stage {
public:
    /** @brief 敵の挙動・モデル・弾幕を組み合わせた構成種別 */
    enum EnemyType {
        BasicEnemy = 0,
        HeavyEnemy = 1,
        BossEnemy = 2,
        StraightShooterEnemy = 3,
        ArmoredEnemy = 4,
        CircleShooterEnemy = 5,
        SquareShooterEnemy = 6,
        DiveRusherEnemy = 7,
        MissileShooterEnemy = 8,
        LinkedLaserEnemy = 9,
        WallSecurityDroneEnemy = 10,
        ScriptedEnemy = 11
    };

    struct BossBullet {
        float offsetX = 0.0f;
        float offsetY = 0.0f;
        float vx = 0.0f;
        float vy = 0.0f;
    };

    /** @brief 出現させる敵1体分の設定 */
    struct EnemySpawnRule {
        int enemyType = BasicEnemy;
        // ScriptedEnemyが実行する行動スクリプト番号
        int scriptId = 0;
        // 行動スクリプトの上下を反転するか
        bool mirror = false;
        float sideX = 1.10f;
        float railX = 0.0f;
        float y = 0.0f;
        float railZ = SideScrollingShooter::EnemyRailFarZ;
    };

    /**
     * @brief 敵出現シートを指定して初期化する
     * @param sheet 敵出現シート（道中の敵を出さないステージはnullptr）
     */
    explicit Stage(const SpawnSheet::Sheet* sheet = nullptr) : m_sheet(sheet) {
    }
    virtual ~Stage() = default;
    virtual int StageIndex() const = 0;
    virtual float BossStartDistance() const {
        return SideScrollingShooter::BossStartDistance;
    }
    virtual int BossMaxHp() const {
        return BossEnemyBehaviorInstance().MaxHpForStage(StageIndex());
    }
    /**
     * @brief 撃破時の飛散部品に重力を適用するか取得する
     * @return 重力を適用するステージの場合true、適用しない場合false
     */
    virtual bool HasDebrisGravity() const {
        return false;
    }
    /**
     * @brief 1チャプターの長さを取得する
     * @return 1チャプターのフレーム数
     */
    virtual int ChapterFrameLength() const {
        return m_sheet != nullptr ? m_sheet->chapterLength : SideScrollingShooter::ChapterLengthFrames;
    }
    /**
     * @brief ボス戦までのチャプター数を取得する
     * @return チャプター数
     */
    int ChapterCount() const {
        return m_sheet != nullptr ? m_sheet->chapterCount : 3;
    }
    /**
     * @brief 指定チャプターの終了フレームを取得する
     * @param chapterNumber チャプター番号
     * @return 指定チャプターの終了フレーム
     */
    virtual int ChapterEndFrame(int chapterNumber) const {
        return chapterNumber * ChapterFrameLength();
    }
    /**
     * @brief 指定フレームで出現させる敵を敵出現シートから取得する
     * @param frame 現在のステージフレーム
     * @param spawnIndex 同一フレーム内で取得する出現候補の番号
     * @param spawn 出現設定の格納先
     * @param chapterNumber 現在チャプター番号の格納先
     * @return 敵を出現させる場合true、出現させない場合false
     */
    bool TrySelectEnemySpawn(int frame, int spawnIndex,
        EnemySpawnRule& spawn, int& chapterNumber) const {
        // 現在フレームが属するチャプターを求める
        if (m_sheet == nullptr || frame < 0) return false;
        const int length = m_sheet->chapterLength;
        const int chapterIndex = frame / length;
        if (chapterIndex >= m_sheet->chapterCount) return false;
        chapterNumber = chapterIndex + 1;
        const int chapterFrame = frame - chapterIndex * length;

        // 出現タイミングに当たる規則のうちspawnIndex番目を選ぶ
        int matchedIndex = 0;
        for (int i = m_sheet->chapterFirstRule[chapterIndex]; i < m_sheet->chapterFirstRule[chapterIndex + 1]; ++i) {
            const SpawnSheet::Rule& rule = m_sheet->rules[i];
            const int elapsed = chapterFrame - rule.firstFrame;
            const int nth = rule.interval > 0 ? elapsed / rule.interval : 0;
            if (elapsed < 0 || elapsed != nth * rule.interval) continue;
            if (rule.count > 0 && nth >= rule.count) continue;
            if (matchedIndex++ != spawnIndex) continue;

            // 固定小数点の位置を展開する
            const bool mirror = (rule.flags & SpawnSheet::MirrorY) != 0;
            spawn = { rule.enemyType, rule.scriptId, mirror, rule.sideX / 40.0f, rule.railX / 100.0f,
                rule.y / 64.0f, static_cast<float>(rule.railZ) };
            if (rule.flags & SpawnSheet::RandomPosition) {
                spawn.y = GameplayRandom::Range(-0.86f, 0.86f);
                spawn.railX = GameplayRandom::Range(-1.0f, 1.0f);
            }

            return true;
        }
        return false;
    }
    virtual void ConfigureEnemy(SideScrollingShooter& shooter, Enemy& enemy,
        int enemyType, int frame, int kills, bool railMode) const {
        EnemyBehaviorForType(enemyType).ConfigureSpawn(
            shooter, enemy, frame, kills, railMode, StageIndex());
    }
    virtual void ConfigureBoss(Enemy& boss, bool railMode) const {
        BossEnemyBehaviorInstance().ConfigureBossSpawn(boss, railMode, StageIndex());
    }
    /**
     * @brief ボスの3Dモード基準点を設定する
     * @param boss 基準点へ移動するボス
     * @return なし
     */
    virtual void ConfigureBossRailAnchor(Enemy& boss) const {
        boss.x = 0.0f;
        boss.y = 0.0f;
        boss.z = 48.0f;
        boss.baseX = boss.x;
        boss.baseY = boss.y;
        boss.baseZ = boss.z;
    }
    /**
     * @brief ボスの2Dモード基準点を設定する
     * @param boss 基準点へ移動するボス
     * @return なし
     */
    virtual void ConfigureBossSideAnchor(Enemy& boss) const {
        boss.x = 1.80f;
        boss.y = 0.0f;
        boss.z = ToRailZFromSideX(boss.x);
        boss.baseX = boss.x;
        boss.baseY = boss.y;
        boss.baseZ = boss.z;
    }
    /**
     * @brief ボス部位HPを設定する
     * @param boss 部位HPを設定するボス
     * @return なし
     */
    virtual void ConfigureBossPartHp(Enemy& boss) const {
        boss.bossPartHp = { 120, 180, 180, 150, 150 };
    }
    /**
     * @brief 部位破壊時にボス本体へ与えるダメージを取得する
     * @param part 破壊された部位
     * @return 本体へ与えるダメージ
     */
    virtual int BossPartBreakDamage(BossPart part) const {
        (void)part;
        return 120;
    }
    /**
     * @brief ボスの移動を更新する
     * @param shooter ゲーム本体
     * @param boss 更新するボス
     * @return なし
     */
    virtual void TickBoss(SideScrollingShooter& shooter, Enemy& boss) const {
        BossEnemyBehaviorInstance().Tick(shooter, boss);
    }
    /**
     * @brief ボスが弾幕を止める特殊攻撃中か取得する
     * @param shooter ゲーム本体
     * @param boss 判定するボス
     * @return 特殊攻撃中の場合true、通常攻撃中の場合false
     */
    virtual bool IsBossSpecialAttackActive(const SideScrollingShooter& shooter, const Enemy& boss) const {
        (void)shooter;
        (void)boss;
        return false;
    }
    /**
     * @brief ボス弾幕の発射間隔を取得する
     * @param phase 現在のボス攻撃フェーズ
     * @return 発射間隔
     */
    virtual int BossAttackInterval(BossPhase phase) const {
        return phase == BossNormalPhase1 || phase == BossNormalPhase2 ? 120 : 84;
    }
    /**
     * @brief 本体HPからボス攻撃フェーズを取得する
     * @param hp 現在の本体HP
     * @param maxHp 本体の最大HP
     * @return ボス攻撃フェーズ
     */
    virtual int BossPhaseForHp(int hp, int maxHp) const {
        return SideScrollingShooter::BossPhaseForHp(hp, maxHp);
    }
    virtual int BossBulletCount(bool railMode) const = 0;
    virtual BossBullet GetBossBullet(int index, bool railMode) const = 0;
    /**
     * @brief 指定部位・フェーズの弾数を取得する
     * @param part 発射するボス部位
     * @param phase 現在のボス攻撃フェーズ
     * @param railMode レール表示中か
    * @return 発射する弾数
    */
    virtual int BossPartBulletCount(BossPart part, BossPhase phase, bool railMode) const {
        if (part == BossNose) return BossBulletCount(railMode);
        if (part == BossLeftWing || part == BossRightWing) {
            return phase == BossSpecialPhase1 || phase == BossSpecialPhase2 ? 3 : 2;
        }
        return phase == BossSpecialPhase1 || phase == BossSpecialPhase2 ? 2 : 1;
    }
    /**
     * @brief 指定部位・フェーズの弾幕内の弾を取得する
     * @param part 発射するボス部位
     * @param phase 現在のボス攻撃フェーズ
     * @param index 弾幕内の弾番号
     * @param railMode レール表示中か
     * @return 発射位置オフセットと速度
     */
    virtual BossBullet GetBossPartBullet(BossPart part, BossPhase phase, int index, bool railMode) const {
        const int baseCount = BossBulletCount(railMode);
        const int patternIndex = part == BossNose ? index :
            (part == BossLeftWing ? 0 : (part == BossRightWing ? baseCount - 1 : baseCount / 2));
        BossBullet bullet = GetBossBullet(patternIndex, railMode);
        if (phase == BossSpecialPhase1 || phase == BossSpecialPhase2) {
            bullet.vx *= 1.35f;
            bullet.vy += (index - BossPartBulletCount(part, phase, railMode) / 2) * 0.010f;
        }
        return bullet;
    }

private:
    const SpawnSheet::Sheet* m_sheet = nullptr;
};
