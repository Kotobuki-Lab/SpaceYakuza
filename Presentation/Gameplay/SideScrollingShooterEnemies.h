#pragma once

#include <algorithm>
#include <cmath>

/**
 * @brief 敵ごとの初期値、移動、発射間隔を定義する基底クラス
 */
class SideScrollingShooter::EnemyBehavior {
public:
	/** @brief 敵の初期配置候補 */
    // { 2DのX, 3DのX, 上下Y, 3DのZ }
    struct EntryCandidate {
        float sideX = 1.08f;
        float railX = 0.0f;
        float y = 0.0f;
        float railZ = EnemyRailFarZ;
    };

    virtual ~EnemyBehavior() = default;
    virtual int Type() const = 0;
    virtual int MaxHp() const = 0;
    virtual void Tick(SideScrollingShooter& shooter, Enemy& enemy) const = 0;
    virtual int AimedShotInterval() const = 0;
    virtual float AimedShotSpeed() const {
        return 0.018f;
    }
    virtual float RailAimedShotSpeed() const {
        return 0.42f;
    }
    virtual int MaxHpForStage(int) const {
        return MaxHp();
    }
    virtual int AimedShotIntervalForStage(int) const {
        return AimedShotInterval();
    }
    virtual void FireSpecial(SideScrollingShooter&, Enemy&) const {
    }
    virtual void ConfigureSpawn(SideScrollingShooter& shooter, Enemy& enemy,
        int frame, int kills, bool railMode, int stageIndex) const {
        (void)shooter;
        ConfigureStats(enemy, stageIndex);
        ConfigureDefaultEntry(enemy, frame, kills, railMode, stageIndex);
        enemy.phase = static_cast<float>((frame + (stageIndex - 1) * 17) % 47) * 0.17f;
    }
    virtual void ConfigureBossSpawn(Enemy& enemy, bool railMode, int stageIndex) const {
        ConfigureStats(enemy, stageIndex);
        enemy.barrageCooldown = 0;
        enemy.randomVolley = 0;
        enemy.active = true;
        enemy.collisionEnabled = true;
        enemy.x = 1.16f;
        enemy.y = 0.0f;
        enemy.z = railMode ? (stageIndex >= 2 ? 52.0f : 48.0f) : ToRailZFromSideX(enemy.x);
        enemy.baseX = 0.0f;
        enemy.baseY = 0.0f;
        enemy.phase = 0.0f;
    }
    virtual float CollisionRadius(const Enemy& enemy) const {
        return enemy.type == 2 ? 0.18f : 0.065f;
    }
    virtual float CollisionRadius3D(const Enemy& enemy) const {
        return enemy.type == 2 ? 1.6f : 0.7f;
    }
    virtual float ShotHitRadius3D(const Enemy& enemy) const {
        return enemy.type == 2 ? 1.5f : 0.66f;
    }
    virtual int Score(const Enemy& enemy) const {
        return enemy.type == 0 ? 100 : 250;
    }
    virtual float RenderScale() const {
        return 1.0f;
    }

protected:
    void ConfigureStats(Enemy& enemy, int stageIndex) const {
        enemy.type = Type();
        enemy.behavior = this;
        enemy.hp = MaxHpForStage(stageIndex);
        enemy.pendingHomingHalfDamage = false;
        enemy.maxHp = enemy.hp;
        enemy.shotInterval = AimedShotIntervalForStage(stageIndex);
        enemy.age = 0;
        enemy.meteorImmuneUntilAge = 0;
        enemy.motionAge = 0;
    }

    int SelectEntryCandidateIndex(int frame, int kills, int stageIndex) const {
        return (frame / 30 + kills * 2 + Type() * 3 + stageIndex) % EntryCandidateCount(stageIndex);
    }

    virtual int EntryCandidateCount(int stageIndex) const {
        return stageIndex >= 2 ? 5 : 4;
    }

    virtual EntryCandidate EntryCandidateAt(int index, int stageIndex) const {
        // { 2DのX, 3DのX, 上下Y, 3DのZ }
        constexpr EntryCandidate Stage1Candidates[] = {
            {1.08f, -0.72f, -0.54f, EnemyRailFarZ},
            {1.10f, -0.22f, 0.36f, EnemyRailFarZ},
            {1.12f, 0.42f, -0.12f, EnemyRailFarZ},
            {1.14f, 0.70f, 0.58f, EnemyRailFarZ}
        };
        constexpr EntryCandidate Stage2Candidates[] = {
            {1.08f, -0.85f, -0.68f, EnemyRailFarZ},
            {1.10f, -0.40f, 0.54f, EnemyRailFarZ},
            {1.12f, 0.05f, -0.18f, EnemyRailFarZ},
            {1.14f, 0.48f, 0.18f, EnemyRailFarZ},
            {1.16f, 0.82f, 0.68f, EnemyRailFarZ}
        };
        if (stageIndex >= 2) {
            return Stage2Candidates[index % (sizeof(Stage2Candidates) / sizeof(Stage2Candidates[0]))];
        }
        return Stage1Candidates[index % (sizeof(Stage1Candidates) / sizeof(Stage1Candidates[0]))];
    }

    int EdgeEntryCandidateCount() const {
        return 4;
    }

    EntryCandidate EdgeEntryCandidateAt(int index, int stageIndex) const {
        const bool lateStage = stageIndex >= 2;
        constexpr EntryCandidate Stage1Candidates[] = {
            {1.10f, -0.78f, 0.86f, 48.0f},
            {1.12f, -0.18f, -0.86f, 42.0f},
            {1.14f, 0.35f, 0.25f, 54.0f},
            {1.16f, 0.78f, -0.25f, 36.0f}
        };
        constexpr EntryCandidate Stage2Candidates[] = {
            {1.10f, -0.82f, 0.88f, 50.0f},
            {1.12f, -0.28f, -0.88f, 40.0f},
            {1.14f, 0.28f, 0.88f, 56.0f},
            {1.16f, 0.82f, -0.88f, 34.0f}
        };
        if (lateStage) {
            return Stage2Candidates[index % (sizeof(Stage2Candidates) / sizeof(Stage2Candidates[0]))];
        }
        return Stage1Candidates[index % (sizeof(Stage1Candidates) / sizeof(Stage1Candidates[0]))];
    }

    void ConfigureDefaultEntry(Enemy& enemy, int frame, int kills, bool railMode, int stageIndex) const {
        const EntryCandidate candidate = EntryCandidateAt(
            SelectEntryCandidateIndex(frame, kills, stageIndex), stageIndex);
        enemy.baseX = railMode ? candidate.railX : candidate.sideX;
        enemy.x = enemy.baseX;
        enemy.baseY = candidate.y;
        enemy.y = enemy.baseY;
        enemy.z = railMode ? candidate.railZ : ToRailZFromSideX(enemy.x);
    }
};

/**
 * @brief 小型の通常敵を制御する
 */
class SideScrollingShooter::BasicEnemyBehavior final : public SideScrollingShooter::EnemyBehavior {
public:
    /** @brief 3Dモード時の自機狙い弾速度 */
    static constexpr float RailAimedShotSpeed3D = 0.22f;
    static_assert(RailAimedShotSpeed3D > 0.0f);

    int Type() const override {
        return 0;
    }

    int MaxHp() const override {
        return 2;
    }

    void Tick(SideScrollingShooter& shooter, Enemy& enemy) const override {
        if (shooter.IsRailGameplayActive()) {
            enemy.z -= 0.42f;
            enemy.x = enemy.baseX + std::sin(enemy.phase + enemy.age * 0.045f) * 0.16f;
        } else {
            enemy.x -= 0.010f;
            enemy.z = ToRailZFromSideX(enemy.x);
        }
        enemy.y = enemy.baseY + std::sin(enemy.phase + enemy.age * 0.055f) * 0.10f;
    }

    int AimedShotInterval() const override {
        return 105;
    }

    float AimedShotSpeed() const override {
        return 0.018f;
    }

    float RailAimedShotSpeed() const override {
        return RailAimedShotSpeed3D;
    }

    int AimedShotIntervalForStage(int stageIndex) const override {
        return stageIndex >= 2 ? 92 : AimedShotInterval();
    }

    int Score(const Enemy&) const override {
        return 100;
    }
};

/**
 * @brief 耐久力のある通常敵を制御する
 */
class SideScrollingShooter::HeavyEnemyBehavior final : public SideScrollingShooter::EnemyBehavior {
public:
    /** @brief 3Dモード時の自機狙い弾速度 */
    static constexpr float RailAimedShotSpeed3D = 0.28f;
    static_assert(RailAimedShotSpeed3D > 0.0f);

    int Type() const override {
        return 1;
    }

    int MaxHp() const override {
        return 9;
    }

    void Tick(SideScrollingShooter& shooter, Enemy& enemy) const override {
        if (shooter.IsRailGameplayActive()) {
            enemy.z -= 0.30f;
            enemy.x = enemy.baseX + std::sin(enemy.phase + enemy.age * 0.045f) * 0.24f;
        } else {
            enemy.x -= 0.007f;
            enemy.z = ToRailZFromSideX(enemy.x);
        }
        enemy.y = enemy.baseY + std::sin(enemy.phase + enemy.age * 0.055f) * 0.18f;
    }

    int AimedShotInterval() const override {
        return 72;
    }

    float AimedShotSpeed() const override {
        return 0.017f;
    }

    float RailAimedShotSpeed() const override {
        return RailAimedShotSpeed3D;
    }

    int AimedShotIntervalForStage(int stageIndex) const override {
        return stageIndex >= 2 ? 64 : AimedShotInterval();
    }

    int Score(const Enemy&) const override {
        return 250;
    }

    float RenderScale() const override {
        return 1.28f;
    }
};

/**
 * @brief 高耐久の重装敵を制御する
 */
class SideScrollingShooter::ArmoredEnemyBehavior final : public SideScrollingShooter::EnemyBehavior {
public:
    /** @brief 3Dモード時の自機狙い弾速度 */
    static constexpr float RailAimedShotSpeed3D = 0.24f;
    static_assert(RailAimedShotSpeed3D > 0.0f);

    int Type() const override {
        return 4;
    }

    int MaxHp() const override {
        return 24;
    }

    void Tick(SideScrollingShooter& shooter, Enemy& enemy) const override {
        if (shooter.IsRailGameplayActive()) {
            enemy.z -= 0.25f;
            enemy.x = enemy.baseX + std::sin(enemy.phase + enemy.age * 0.038f) * 0.30f;
        } else {
            enemy.x -= 0.006f;
            enemy.z = ToRailZFromSideX(enemy.x);
        }
        enemy.y = enemy.baseY + std::sin(enemy.phase + enemy.age * 0.050f) * 0.16f;
    }

    int AimedShotInterval() const override {
        return 64;
    }

    float AimedShotSpeed() const override {
        return 0.016f;
    }

    float RailAimedShotSpeed() const override {
        return RailAimedShotSpeed3D;
    }

    int Score(const Enemy&) const override {
        return 320;
    }

    float RenderScale() const override {
        return 1.40f;
    }
};

/**
 * @brief 自機狙い弾を高頻度で発射する直進狙撃機を制御する
 */
class SideScrollingShooter::StraightShooterEnemyBehavior final : public SideScrollingShooter::EnemyBehavior {
public:
    int Type() const override {
        return 3;
    }

    int MaxHp() const override {
        return 2;
    }

    void ConfigureSpawn(SideScrollingShooter& shooter, Enemy& enemy,
        int frame, int kills, bool railMode, int stageIndex) const override {
        (void)shooter;
        ConfigureStats(enemy, stageIndex);
        const EntryCandidate candidate = EntryCandidateAt(
            SelectEntryCandidateIndex(frame, kills, stageIndex), stageIndex);
        enemy.baseX = railMode ? candidate.railX : candidate.sideX;
        enemy.x = enemy.baseX;
        enemy.z = railMode ? candidate.railZ : ToRailZFromSideX(enemy.x);
        enemy.baseY = candidate.y;
        enemy.y = enemy.baseY;
        enemy.phase = 0.0f;
    }

    void Tick(SideScrollingShooter& shooter, Enemy& enemy) const override {
        if (shooter.IsRailGameplayActive()) {
            enemy.z -= 0.36f;
            enemy.x = enemy.baseX;
        } else {
            enemy.x -= 0.020f;
            enemy.z = ToRailZFromSideX(enemy.x);
        }
        enemy.y = enemy.baseY;
    }

    int AimedShotInterval() const override {
        return 32;
    }

    float AimedShotSpeed() const override {
        return 0.020f;
    }

    float RailAimedShotSpeed() const override {
        return 0.38f;
    }

    int AimedShotIntervalForStage(int stageIndex) const override {
        return stageIndex >= 2 ? 28 : AimedShotInterval();
    }

    int Score(const Enemy&) const override {
        return 180;
    }

    float RenderScale() const override {
        return 1.12f;
    }

protected:
    int EntryCandidateCount(int) const override {
        return EdgeEntryCandidateCount();
    }

    EntryCandidate EntryCandidateAt(int index, int stageIndex) const override {
        return EdgeEntryCandidateAt(index, stageIndex);
    }
};

/**
 * @brief 高所で停止してから自機位置へ降下突撃する敵を制御する
 */
class SideScrollingShooter::DiveRusherEnemyBehavior final : public SideScrollingShooter::EnemyBehavior {
public:
    int Type() const override {
        return 7;
    }

    int MaxHp() const override {
        return 9;
    }

    void ConfigureSpawn(SideScrollingShooter& shooter, Enemy& enemy,
        int frame, int kills, bool railMode, int stageIndex) const override {
        (void)shooter;
        ConfigureStats(enemy, stageIndex);
        const EntryCandidate candidate = EntryCandidateAt(
            SelectEntryCandidateIndex(frame, kills, stageIndex), stageIndex);
        enemy.baseX = railMode ? candidate.railX : candidate.sideX;
        enemy.x = enemy.baseX;
        enemy.z = railMode ? candidate.railZ : ToRailZFromSideX(enemy.x);
        enemy.baseY = HighY();
        enemy.y = enemy.baseY;
        enemy.phase = 0.0f;
    }

    void Tick(SideScrollingShooter& shooter, Enemy& enemy) const override {
        if (enemy.phase < 1.0f) {
            TickApproach(shooter, enemy);
            return;
        }
        if (enemy.phase < 2.0f) {
            TickStop(enemy);
            return;
        }
        if (enemy.phase < 3.0f) {
            TickDiveCurve(shooter, enemy);
            return;
        }
        TickRush(shooter, enemy);
    }

    int AimedShotInterval() const override {
        return 0;
    }

    int Score(const Enemy&) const override {
        return 220;
    }

    float RenderScale() const override {
        return 1.16f;
    }

    static constexpr float HighY() {
        return 0.96f;
    }

private:
    static constexpr float SideTriggerLeadX = 1.52f;
    static constexpr float RailTriggerLeadZ = 25.0f;
    static constexpr int StopFrames = 24;
    static constexpr int DiveCurveFrames = 42;
    static constexpr float SideApproachSpeed = 0.020f;
    static constexpr float RailApproachSpeed = 0.36f;
    static constexpr float SideRushSpeed = 0.034f;
    static constexpr float RailRushSpeed = 0.72f;
    static_assert(SideTriggerLeadX > 0.0f);
    static_assert(RailTriggerLeadZ > 0.0f);
    static_assert(StopFrames > 0);
    static_assert(DiveCurveFrames > 1);

    void TickApproach(SideScrollingShooter& shooter, Enemy& enemy) const {
        if (shooter.IsRailGameplayActive()) {
            enemy.z -= RailApproachSpeed;
            enemy.x = enemy.baseX;
            enemy.y = enemy.baseY;
            if (enemy.z <= SideScrollingShooter::PlayerRailZ + RailTriggerLeadZ) {
                BeginStop(shooter, enemy);
            }
            return;
        }

        enemy.x -= SideApproachSpeed;
        enemy.z = ToRailZFromSideX(enemy.x);
        enemy.y = enemy.baseY;
        if (enemy.x <= shooter.Player().m_playerX + SideTriggerLeadX) {
            BeginStop(shooter, enemy);
        }
    }

    void BeginStop(const SideScrollingShooter& shooter, Enemy& enemy) const {
        enemy.phase = 1.0f;
        enemy.motionAge = 0;
        enemy.actionX = shooter.Player().m_playerX;
        enemy.actionY = shooter.Player().m_playerY;
        enemy.actionZ = shooter.IsRailGameplayActive() ?
            SideScrollingShooter::PlayerRailZ : ToRailZFromSideX(shooter.Player().m_playerX);
    }

    void TickStop(Enemy& enemy) const {
        ++enemy.motionAge;
        if (enemy.motionAge < StopFrames) return;

        enemy.phase = 2.0f;
        enemy.motionAge = 0;
        enemy.turretAimX = enemy.x;
        enemy.turretAimY = enemy.y;
        enemy.turretAimZ = enemy.z;
    }

    void TickDiveCurve(SideScrollingShooter& shooter, Enemy& enemy) const {
        ++enemy.motionAge;
        const float progress = Math::Clamp01(
            static_cast<float>(enemy.motionAge) / static_cast<float>(DiveCurveFrames));
        const float horizontal = 1.0f - std::cos(progress * Math::HalfPi);
        const float vertical = std::sin(progress * Math::HalfPi);
        enemy.x = Math::Lerp(enemy.turretAimX, enemy.actionX, horizontal);
        enemy.y = Math::Lerp(enemy.turretAimY, enemy.actionY, vertical);
        enemy.z = Math::Lerp(enemy.turretAimZ, enemy.actionZ, horizontal);
        if (!shooter.IsRailGameplayActive()) {
            enemy.z = ToRailZFromSideX(enemy.x);
        }
        if (enemy.motionAge < DiveCurveFrames) return;

        enemy.phase = 3.0f;
        enemy.x = enemy.actionX;
        enemy.y = enemy.actionY;
        enemy.z = enemy.actionZ;
    }

    void TickRush(SideScrollingShooter& shooter, Enemy& enemy) const {
        if (shooter.IsRailGameplayActive()) {
            enemy.z -= RailRushSpeed;
            return;
        }

        enemy.x -= SideRushSpeed;
        enemy.z = ToRailZFromSideX(enemy.x);
    }
};

/**
 * @brief 停止後に円形弾幕を撃つ砲台機を制御する
 */
class SideScrollingShooter::CircleShooterEnemyBehavior : public SideScrollingShooter::EnemyBehavior {
public:
    int Type() const override {
        return 5;
    }

    int MaxHp() const override {
        return 9;
    }

    void ConfigureSpawn(SideScrollingShooter& shooter, Enemy& enemy,
        int frame, int kills, bool railMode, int stageIndex) const override {
        ConfigureStats(enemy, stageIndex);
        const EntryCandidate candidate = SelectFreeCandidate(shooter, enemy, frame, kills, stageIndex);
        enemy.baseX = railMode ? candidate.railX : candidate.sideX;
        enemy.x = enemy.baseX;
        enemy.z = railMode ? candidate.railZ : ToRailZFromSideX(enemy.x);
        enemy.baseY = candidate.y;
        enemy.y = enemy.baseY;
        enemy.phase = 0.0f;
    }

    void Tick(SideScrollingShooter& shooter, Enemy& enemy) const override {
        if (shooter.IsRailGameplayActive()) {
            // 3DではXはレーン位置として固定し、奥行き方向へ進んでから砲撃位置で停止する
            constexpr float StopZ = PlayerRailZ + 24.0f;
            static_assert(StopZ < EnemyRailFarZ);
            enemy.x = enemy.baseX;
            enemy.z = (std::max)(enemy.z - 0.30f, StopZ);
            enemy.y = enemy.baseY;
            FireSpecial(shooter, enemy);
            return;
        }

        // 2Dでは画面右端から侵入し、砲撃後は左へ離脱する
        constexpr float StopX = 0.75f;
        constexpr int ExitAge = 288;
        static_assert(ExitAge > 72);
        if (enemy.age >= ExitAge || enemy.x > StopX) {
            enemy.x -= 0.012f;
        } else {
            enemy.x = StopX;
        }
        enemy.z = ToRailZFromSideX(enemy.x);
        enemy.y = enemy.baseY;
        FireSpecial(shooter, enemy);
    }

    int AimedShotInterval() const override {
        return 0;
    }

    float RingShotSpeed() const {
        return 0.58f;
    }

    float RingSpreadSpeed() const {
        return 0.010f;
    }

    int Score(const Enemy&) const override {
        return 280;
    }

    float RenderScale() const override {
        return 1.22f;
    }

    void FireSpecial(SideScrollingShooter& shooter, Enemy& enemy) const override {
        if (enemy.age < 36 || enemy.age % 72 != 0) {
            return;
        }
        if (!shooter.CanSpawnEnemyProjectile(enemy.x, enemy.y, enemy.z)) return;

        constexpr int BulletCount = 8;
        if (shooter.IsRailGameplayActive()) {
            constexpr float Radius = 0.22f;
            for (int i = 0; i < BulletCount; ++i) {
                const float angle = static_cast<float>(i) * Math::TwoPi / static_cast<float>(BulletCount);
                const float cx = std::cos(angle);
                const float sy = std::sin(angle);
                shooter.SpawnShotDirect(enemy.x + cx * Radius, enemy.y + sy * Radius, enemy.z,
                    cx * RingSpreadSpeed(), sy * RingSpreadSpeed() * 1.4f, -RingShotSpeed(), true, i, BulletCount);
            }
            shooter.PlayBossMachineGunSound();
            return;
        }

        for (int i = 0; i < BulletCount; ++i) {
            const float offsetY = (static_cast<float>(i) - 3.5f) * 0.075f;
            shooter.SpawnShotDirect(enemy.x - 0.06f, enemy.y + offsetY, ToRailZFromSideX(enemy.x),
                -AimedShotSpeed(), 0.0f, 0.0f, true, i, BulletCount);
        }
        shooter.PlayBossMachineGunSound();
    }

protected:
    int EntryCandidateCount(int) const override {
        return EdgeEntryCandidateCount();
    }

    EntryCandidate EntryCandidateAt(int index, int stageIndex) const override {
        const bool lateStage = stageIndex >= 2;
        constexpr EntryCandidate Stage1Candidates[] = {
            {1.10f, -0.78f, 0.86f, 48.0f},
            {1.12f, -0.18f, 0.32f, 42.0f},
            {1.14f, 0.35f, -0.32f, 54.0f},
            {1.16f, 0.78f, -0.86f, 36.0f}
        };
        constexpr EntryCandidate Stage2Candidates[] = {
            {1.10f, -0.82f, 0.86f, 50.0f},
            {1.12f, -0.28f, 0.32f, 40.0f},
            {1.14f, 0.28f, -0.32f, 56.0f},
            {1.16f, 0.82f, -0.86f, 34.0f}
        };
        if (lateStage) {
            return Stage2Candidates[index % (sizeof(Stage2Candidates) / sizeof(Stage2Candidates[0]))];
        }
        return Stage1Candidates[index % (sizeof(Stage1Candidates) / sizeof(Stage1Candidates[0]))];
    }

	// 同じ場所に出現している敵がいないか確認し、空いている候補を返す
    EntryCandidate SelectFreeCandidate(const SideScrollingShooter& shooter,
        const Enemy& spawningEnemy, int frame, int kills, int stageIndex) const {
        const int firstIndex = SelectEntryCandidateIndex(frame, kills, stageIndex);
        const int candidateCount = EntryCandidateCount(stageIndex);
        for (int offset = 0; offset < candidateCount; ++offset) {
            const EntryCandidate candidate = EntryCandidateAt(firstIndex + offset, stageIndex);
            if (!IsLaneOccupied(shooter, spawningEnemy, candidate.y)) {
                return candidate;
            }
        }
        return EntryCandidateAt(firstIndex, stageIndex);
    }

    bool IsLaneOccupied(const SideScrollingShooter& shooter,
        const Enemy& spawningEnemy, float laneY) const {
        for (const auto& enemy : shooter.m_enemies) {
            if (&enemy == &spawningEnemy || !enemy.active || enemy.type != Type()) {
                continue;
            }
            if (std::abs(enemy.baseY - laneY) < 0.05f) {
                return true;
            }
        }
        return false;
    }
};

/**
 * @brief 停止後に正方形型の拡散弾幕を撃つ
 */
class SideScrollingShooter::SquareShooterEnemyBehavior final : public SideScrollingShooter::CircleShooterEnemyBehavior {
public:
    int Type() const override {
        return 6;
    }

	int MaxHp() const override {
		return 24;
	}

    int Score(const Enemy&) const override {
        return 340;
    }

    void FireSpecial(SideScrollingShooter& shooter, Enemy& enemy) const override {
        if (enemy.age < 36 || enemy.age % 72 != 0) {
            return;
        }
        if (!shooter.CanSpawnEnemyProjectile(enemy.x, enemy.y, enemy.z)) return;

        if (shooter.IsRailGameplayActive()) {
            // 3Dでは同一点から5x5の格子へ徐々に拡散させる
            constexpr int GridSize = 5;
            constexpr int BulletCount = GridSize * GridSize;
            constexpr float SpreadSpeed = 0.010f;
            constexpr float RowScale = 1.4f;
            for (int i = 0; i < BulletCount; ++i) {
                const int column = i % GridSize;
                const int row = i / GridSize;
                const float vx = static_cast<float>(column - GridSize / 2) * SpreadSpeed;
                const float vy = static_cast<float>(row - GridSize / 2) * SpreadSpeed * RowScale;
                shooter.SpawnShotDirect(enemy.x, enemy.y, enemy.z,
                    vx, vy, -RingShotSpeed(), true, i, -BulletCount);
            }
            shooter.PlayBossMachineGunSound();
            return;
        }

        // 2Dでは同一点から縦1列5発へ徐々に拡散させる
        constexpr int BulletCount = 5;
        constexpr float SpreadSpeed = 0.010f;
        for (int i = 0; i < BulletCount; ++i) {
            const float vy = static_cast<float>(i - BulletCount / 2) * SpreadSpeed;
            shooter.SpawnShotDirect(enemy.x - 0.06f, enemy.y, ToRailZFromSideX(enemy.x),
                -AimedShotSpeed(), vy, 0.0f, true, i, -BulletCount);
        }
        shooter.PlayBossMachineGunSound();
    }
};

/**
 * @brief 下側で停止してからミサイルを定期発射する敵を制御する
 */
class SideScrollingShooter::MissileShooterEnemyBehavior final : public SideScrollingShooter::CircleShooterEnemyBehavior {
public:
    int Type() const override {
        return 8;
    }

    int MaxHp() const override {
        return 9;
    }

    int Score(const Enemy&) const override {
        return 300;
    }

    float RenderScale() const override {
        return 1.24f;
    }

    void Tick(SideScrollingShooter& shooter, Enemy& enemy) const override {
        if (shooter.IsRailGameplayActive()) {
            // 3DではZ方向へ侵入して指定位置で停止する
            enemy.x = enemy.baseX;
            enemy.z = (std::max)(enemy.z - ApproachRailSpeed, StopRailZ);
            enemy.y = enemy.baseY;
            FireSpecial(shooter, enemy);
            return;
        }

        // 2Dでは右端から侵入して指定Xで停止する
        if (enemy.x > StopSideX) {
            enemy.x -= ApproachSideSpeed;
        } else {
            enemy.x = StopSideX;
        }
        enemy.z = ToRailZFromSideX(enemy.x);
        enemy.y = enemy.baseY;
        FireSpecial(shooter, enemy);
    }

    void FireSpecial(SideScrollingShooter& shooter, Enemy& enemy) const override {
        if (enemy.age < FirstMissileFrame || enemy.age % MissileIntervalFrames != 0) {
            return;
        }
        const float side = (enemy.age / MissileIntervalFrames) % 2 == 0 ? -1.0f : 1.0f;
        SpawnStage2DelayedMissile(shooter, enemy.x, enemy.y, enemy.z + side * MissileSideOffsetZ);
    }

    static constexpr float LowY() {
        return -0.92f;
    }

private:
    static constexpr float StopSideX = 1.75f;
    static constexpr float StopRailZ = SideScrollingShooter::PlayerRailZ + 24.0f;
    static constexpr float ApproachSideSpeed = 0.012f;
    static constexpr float ApproachRailSpeed = 0.30f;
    static constexpr int FirstMissileFrame = 72;
    static constexpr int MissileIntervalFrames = 96;
    static constexpr float MissileLaunchVelocity = 0.09f;
    static constexpr float MissileSideOffsetZ = 0.35f;
    static_assert(StopRailZ < SideScrollingShooter::EnemyRailFarZ);
    static_assert(FirstMissileFrame > 0);
    static_assert(MissileIntervalFrames > 0);

    /**
     * @brief Stage2ボスの遅延点火と同じ形式のミサイルを生成する
     * @param shooter 弾を生成するゲーム本体
     * @param x 発射X座標
     * @param y 発射Y座標
     * @param z 発射Z座標
     * @return なし
     */
    static void SpawnStage2DelayedMissile(
        SideScrollingShooter& shooter, float x, float y, float z) {
        if (!shooter.CanSpawnEnemyProjectile(x, y, z)) return;

        for (int shotIndex = 0; shotIndex < shooter.ActiveShotCapacity(); ++shotIndex) {
            auto& shot = shooter.m_shots[shotIndex];
            if (shot.active) continue;
            shot = {};
            shot.x = x;
            shot.y = y;
            shot.z = z;
            shot.transitionSideX = x;
            shot.transitionSideY = y;
            shot.vx = 0.0f;
            shot.vy = MissileLaunchVelocity;
            shot.vz = 0.0f;
            shot.hitRadius = 0.055f;
            shot.damage = 2;
            shot.roadEnemyShot = true;
            shot.enemy = true;
            shot.stage2.kind = ShooterStages::Stage2::ShotKind::Funnel;
            shot.stage2.delayedEngine = true;
            shot.active = true;
            shooter.PlayMissileLaunchSound();
            return;
        }
    }
};

/**
 * @brief 上下2機を接続レーザーで結ぶ敵を制御する
 */
class SideScrollingShooter::LinkedLaserEnemyBehavior final : public SideScrollingShooter::EnemyBehavior {
public:
    int Type() const override {
        return 9;
    }

    int MaxHp() const override {
        return 24;
    }

    void Tick(SideScrollingShooter& shooter, Enemy& enemy) const override {
        if (shooter.IsRailGameplayActive()) {
            enemy.z -= RailMoveSpeed;
            enemy.x = enemy.baseX;
        } else {
            enemy.x -= SideMoveSpeed;
            enemy.z = ToRailZFromSideX(enemy.x);
        }
        enemy.y = enemy.baseY;
    }

    int AimedShotInterval() const override {
        return 0;
    }

    int Score(const Enemy&) const override {
        return 260;
    }

    float RenderScale() const override {
        return 1.08f;
    }

    static constexpr float UpperY() {
        return UpperYValue;
    }

    static constexpr float LowerY() {
        return LowerYValue;
    }

    static constexpr float LaserRadius2D() {
        return LaserRadius2DValue;
    }

    static constexpr float LaserRadius3D() {
        return LaserRadius3DValue;
    }

    static constexpr float LeftRailX() {
        return LeftRailXValue;
    }

    static constexpr float RightRailX() {
        return RightRailXValue;
    }

private:
    static constexpr float UpperYValue = 1.50f;
    static constexpr float LowerYValue = -1.55f;
    static constexpr float LeftRailXValue = -1.0f;
    static constexpr float RightRailXValue = 1.0f;
    static constexpr float LaserRadius2DValue = 0.035f;
    static constexpr float LaserRadius3DValue = 0.24f;
    static constexpr float SideMoveSpeed = 0.012f;
    static constexpr float RailMoveSpeed = 0.24f;
    static_assert(UpperYValue > LowerYValue);
    static_assert(LeftRailXValue < RightRailXValue);
    static_assert(LaserRadius2DValue > 0.0f);
    static_assert(LaserRadius3DValue > 0.0f);
    static_assert(SideMoveSpeed > 0.0f);
    static_assert(RailMoveSpeed > 0.0f);
};

/**
 * @brief PANDD会ビル内部のシャフトを巡回する警備ドローンを制御する
 */
class SideScrollingShooter::WallSecurityDroneEnemyBehavior final
    : public SideScrollingShooter::EnemyBehavior {
public:
    int Type() const override {
        return 10;
    }

    int MaxHp() const override {
        return 24;
    }

    void Tick(SideScrollingShooter& shooter, Enemy& enemy) const override {
        const float patrolAge = static_cast<float>(enemy.age);
        const float progress = ShooterStages::Stage5::Part2RailDroneEntryProgress(enemy.age);
        const float patrolX = enemy.railAnchorX +
            std::sin(enemy.phase + patrolAge * PatrolSpeed) * PatrolWidth;
        const float patrolY = enemy.baseY +
            std::cos(enemy.phase + patrolAge * PatrolSpeed * 1.35f) * PatrolHeight;
        enemy.x = patrolX;
        if (!shooter.IsRailGameplayActive()) {
            // 2Dでは画面上端から降下し、上部を左右に巡回する
            enemy.y = Math::Lerp(ShooterStages::Stage5::ShaftTopSideY, patrolY, progress);
            enemy.z = ToRailZFromSideX(enemy.x);
        } else {
            // 3Dではシャフト上方から降下し、自機の前方を楕円に巡回する
            enemy.y = patrolY;
            enemy.z = enemy.entersWallFromTop ?
                Math::Lerp(ShooterStages::Stage5::ShaftFarZ, WallPatrolZ, progress) : WallPatrolZ;
            if (progress < 1.0f && enemy.entersWallFromTop) return;
            enemy.entersWallFromTop = false;
        }

        // 接触時の照準を連射終了まで固定し、終了後は自機追尾へ戻す
        TickSearchlightAttack(shooter, enemy);
    }

    int AimedShotInterval() const override {
        return 0;
    }

    float RailAimedShotSpeed() const override {
        return 0.52f;
    }

    int Score(const Enemy&) const override {
        return 450;
    }

    float CollisionRadius(const Enemy&) const override {
        return 0.12f;
    }

    float CollisionRadius3D(const Enemy&) const override {
        return 1.15f;
    }

    float ShotHitRadius3D(const Enemy&) const override {
        return 1.05f;
    }

    float RenderScale() const override {
        return 1.45f;
    }

    /**
     * @brief 3Dの巡回高度の固定Z座標を取得する
     * @return 巡回高度のレール座標Z
     */
    static constexpr float WallSurfaceZ() {
        return WallPatrolZ;
    }

private:
    /**
     * @brief レーザーポインターの自機追尾と接触後のマシンガン連射を更新する
     * @param shooter ゲーム本体
     * @param enemy 更新する壁面警備ドローン
     * @return なし
     */
    static void TickSearchlightAttack(SideScrollingShooter& shooter, Enemy& enemy) {
        using namespace ShooterStages::Stage5;

        // 連射中は接触時の方向を維持して一定間隔で発射する
        if (enemy.motionAge > 0) {
            enemy.turretAimX = enemy.attackWarningTargetX;
            enemy.turretAimY = enemy.attackWarningTargetY;
            enemy.attackWarningFrames = enemy.motionAge;
            if (IsDroneMachineGunFireFrame(enemy.motionAge)) {
                FireMachineGun(shooter, enemy);
            }
            if (--enemy.motionAge == 0) {
                enemy.recoilAge = DroneMachineGunCooldownFrames;
                enemy.attackWarningFrames = 0;
            }
            return;
        }

        // 再装填中もポインターを自機へ追従させ、接触後に狙いを固定する
        enemy.turretAimX = Math::Lerp(enemy.turretAimX, shooter.Player().m_playerX, 0.08f);
        enemy.turretAimY = Math::Lerp(enemy.turretAimY, shooter.Player().m_playerY, 0.08f);
        if (enemy.recoilAge > 0) {
            --enemy.recoilAge;
            return;
        }

        // ポインターへ自機が触れた瞬間の地点を連射方向として保存する
        if (!DroneSearchlightTouches(shooter.Player().m_playerX, shooter.Player().m_playerY,
                enemy.turretAimX, enemy.turretAimY, 0.055f)) return;
        enemy.attackWarningTargetX = shooter.Player().m_playerX;
        enemy.attackWarningTargetY = shooter.Player().m_playerY;
        enemy.motionAge = DroneMachineGunBurstFrames;
        enemy.attackWarningFrames = enemy.motionAge;
        FireMachineGun(shooter, enemy);
        --enemy.motionAge;
    }

    /**
     * @brief 接触時に保存した方向へマシンガン弾を一発生成する
     * @param shooter ゲーム本体
     * @param enemy 発射する壁面警備ドローン
     * @return なし
     */
    static void FireMachineGun(SideScrollingShooter& shooter, const Enemy& enemy) {
        if (!shooter.CanSpawnEnemyProjectile(enemy.x, enemy.y, enemy.z)) return;

        const float dx = enemy.attackWarningTargetX - (enemy.x - 0.06f);
        const float dy = enemy.attackWarningTargetY - enemy.y;
        const int shotIndex = (ShooterStages::Stage5::DroneMachineGunBurstFrames -
            enemy.motionAge) / ShooterStages::Stage5::DroneMachineGunShotIntervalFrames;
        if (!shooter.IsRailGameplayActive()) {
            const float length = (std::max)(0.001f, std::sqrt(dx * dx + dy * dy));
            shooter.SpawnShotDirect(enemy.x - 0.06f, enemy.y, enemy.z,
                dx / length * SideShotSpeed, dy / length * SideShotSpeed, 0.0f,
                true, shotIndex, 0);
            shooter.PlayBossMachineGunSound();
            return;
        }

        // 3Dではゲーム座標のXYをワールド比率へ変換して固定地点へ飛ばす
        const float worldDx = ToWorldX(enemy.attackWarningTargetX) - ToWorldX(enemy.x);
        const float worldDy = ToWorldY(enemy.attackWarningTargetY) - ToWorldY(enemy.y);
        const float worldDz = shooter.PlayerRailDepth() - enemy.z;
        const float length = (std::max)(0.001f,
            std::sqrt(worldDx * worldDx + worldDy * worldDy + worldDz * worldDz));
        shooter.SpawnShotDirect(enemy.x, enemy.y, enemy.z,
            FromWorldX(worldDx / length * RailShotSpeed),
            FromWorldY(worldDy / length * RailShotSpeed),
            worldDz / length * RailShotSpeed, true, shotIndex, 0);
        shooter.PlayBossMachineGunSound();
    }

    static constexpr float WallPatrolZ = 34.0f;
    static constexpr float PatrolSpeed = 0.024f;
    static constexpr float PatrolWidth = 0.34f;
    static constexpr float PatrolHeight = 0.22f;
    static constexpr float SideShotSpeed = 0.022f;
    static constexpr float RailShotSpeed = 0.68f;
    static_assert(WallPatrolZ > PlayerRailZ);
    static_assert(PatrolWidth > 0.0f && PatrolHeight > 0.0f);
};

/** @brief Tools/StageEditor.html で編集する敵の行動スクリプト */
namespace EnemyScript {
    /** @brief コマンド種別。角度は度で、0度が右、90度が上 */
    enum Op : std::uint8_t {
        Move = 0,       // frames間、速度(a, b)で移動する。framesが0なら速度だけ設定して次へ進む
        MoveTo = 1,     // frames間で座標(a, b)へ等速移動する
        Aim = 2,        // frames間、開始時の自機方向へ速さaで移動する
        Sine = 3,       // frames間、X速度aで進みながら振幅b・周期cフレームで上下する
        FireRing = 4,   // a発を速さbで全周へ撃つ。cは1発目の角度
        FireFan = 5,    // 自機方向を中心に、a発を合計角度bの範囲へ速さcで撃つ
        Repeat = 6,     // コマンド番号aへ戻る。bは戻る回数で、0なら無限
        Turn = 7,       // 以降のFireRingの1発目の角度をa度回す（回転弾）
        ShotStyle,      // 加速度a・旋回角b・停止までの時間cを以降の弾に設定する
        FireRandom,     // 自機方向を中心に角度幅b・速さcの±25%でa発を散らす
        Weave,          // 3Dでframes間、振幅a・周期bで左右に動く
        ShotLook,       // 形aと色bを以降の弾に設定する
        ShotSplit,      // aフレーム後にb発へ分裂する
        ShotPattern,    // 上下反射a回と段撃ちb段を設定する
        Curve           // frames間で移動速度を合計a度回す
    };

    /** @brief 1コマンド分のデータ */
    struct Command {
        Op op = Move;
        std::uint16_t frames = 0;
        float a = 0.0f;
        float b = 0.0f;
        float c = 0.0f;
    };

    /** @brief 1種類の敵の行動スクリプト */
    struct Definition {
        const Command* commands = nullptr;
        int commandCount = 0;
        int hp = 10;
        int score = 100;
        // HARDで撃破された時に自機へ撃ち返す弾数
        int revenge = 0;
    };
}

#include "Stages/Common/EnemyScripts.h"

/**
 * @brief 行動スクリプトに従って移動と発射を行う敵を制御する
 */
class SideScrollingShooter::ScriptedEnemyBehavior final : public SideScrollingShooter::EnemyBehavior {
public:
    int Type() const override {
        return 11;
    }

    int MaxHp() const override {
        return 10;
    }

    int AimedShotInterval() const override {
        // 発射はスクリプトのコマンドだけで行う
        return 0;
    }

    /**
     * @brief スクリプトのHPと実行状態を初期化する
     * @param shooter ゲーム本体
     * @param enemy 初期化する敵（scriptIdは設定済み）
     * @param frame 現在のステージフレーム
     * @param kills 撃破数
     * @param railMode レール表示中か
     * @param stageIndex ステージ番号
     * @return なし
     */
    void ConfigureSpawn(SideScrollingShooter& shooter, Enemy& enemy,
        int frame, int kills, bool railMode, int stageIndex) const override {
        EnemyBehavior::ConfigureSpawn(shooter, enemy, frame, kills, railMode, stageIndex);
        const EnemyScript::Definition& script = ScriptFor(enemy);
        enemy.hp = script.hp;
        enemy.maxHp = script.hp;
        enemy.scriptPc = 0;
        enemy.scriptCommandAge = 0;
        enemy.scriptLoop = 0;
        enemy.scriptVX = 0.0f;
        enemy.scriptVY = 0.0f;
        enemy.scriptAngle = 0.0f;
        enemy.shotStyle = {};
        enemy.stack = 1;
        enemy.shotShape = enemy.shotColor = 0;
        enemy.randomVolley = 0;
    }

    /**
     * @brief スクリプトを1フレーム進める
     * @param shooter ゲーム本体
     * @param enemy 更新する敵
     * @return なし
     */
    void Tick(SideScrollingShooter& shooter, Enemy& enemy) const override {
        Step(shooter, enemy, ScriptFor(enemy));
    }

    /** @brief 3Dで2Dの横位置1あたりに進む奥行き。2Dの出現X=2.8を奥行き60、消滅X=-2.6を消滅奥行き2へ対応させる */
    static constexpr float RailDepthPerSideX = (EnemyRailFarZ - 2.0f) / (2.8f + 2.6f);
    /** @brief これより上下へ出た敵を消す高さ（2Dの自機の移動範囲±1.6に機体の大きさを足す） */
    static constexpr float ExitY = 2.2f;

    /**
     * @brief スクリプト上の2D横位置を3Dの奥行きへ変換する
     * @param x 2Dの横位置
     * @return 3Dの奥行き
     */
    static float RailZFromScriptX(float x) {
        return 2.0f + (x + 2.6f) * RailDepthPerSideX;
    }

    /**
     * @brief 3Dの奥行きをスクリプト上の2D横位置へ変換する
     * @param z 3Dの奥行き
     * @return 2Dの横位置
     */
    static float ScriptXFromRailZ(float z) {
        return (z - 2.0f) / RailDepthPerSideX - 2.6f;
    }

    int Score(const Enemy& enemy) const override {
        return ScriptFor(enemy).score;
    }

    /**
     * @brief スクリプトのHPから機体の大きさを決める
     *
     * 道中の敵はステージごとに同じモデルのため、大きさで倒しやすさを見分けられるようにする
     * 自機弾は描画したモデルで当たるため、当たり判定も同じ倍率で変わる
     * @param enemy 対象の敵
     * @return 描画と当たり判定の倍率（雑魚0.8、中堅1.0、硬い敵1.3、中型機1.6）
     */
    static float SizeFor(const Enemy& enemy) {
        const int hp = ScriptFor(enemy).hp;
        return hp <= 2 ? 0.8f : hp <= 9 ? 1.0f : hp <= 24 ? 1.3f : 1.6f;
    }

    float CollisionRadius(const Enemy& enemy) const override {
        return EnemyBehavior::CollisionRadius(enemy) * SizeFor(enemy);
    }

    float CollisionRadius3D(const Enemy& enemy) const override {
        return EnemyBehavior::CollisionRadius3D(enemy) * SizeFor(enemy);
    }

    float ShotHitRadius3D(const Enemy& enemy) const override {
        return EnemyBehavior::ShotHitRadius3D(enemy) * SizeFor(enemy);
    }

    /**
     * @brief 指定スクリプトで敵を1フレーム進める
     *
     * 3Dでは2Dの横移動を奥行きへ読み替える（2Dは同じ空間を横から見た画面のため）
     * Weaveは現在のレールXを中心に左右へ動く
     * @param shooter ゲーム本体
     * @param enemy 更新する敵
     * @param script 実行するスクリプト
     * @return なし
     */
    static void Step(SideScrollingShooter& shooter, Enemy& enemy, const EnemyScript::Definition& script) {
        using namespace EnemyScript;
        // 3Dでは奥行きから2Dの横位置を復元してスクリプトを進める
        const bool rail = shooter.IsRailGameplayActive();
        if (rail) enemy.x = ScriptXFromRailZ(enemy.z);

        // 発射や分岐など時間を使わないコマンドは同じフレームで続けて実行する
        // 無限ループで止まらないよう1フレームの実行数に上限を設ける
        for (int executed = 0; enemy.scriptPc < script.commandCount && executed < 16; ++executed) {
            const Command& command = script.commands[enemy.scriptPc];
            if ((enemy.scriptCommandAge == 0 || (!rail && command.op == Weave)) && Begin(shooter, enemy, command)) continue;
            if (enemy.scriptCommandAge < command.frames) {
                ++enemy.scriptCommandAge;
                break;
            }
            ++enemy.scriptPc;
            enemy.scriptCommandAge = 0;
        }

        // 実行中のコマンドに従って移動する
        const bool running = enemy.scriptPc < script.commandCount && enemy.scriptCommandAge > 0;
        const Command* current = running ? &script.commands[enemy.scriptPc] : nullptr;
        if (current && current->op == Curve) {
            // 移動前に速度を1フレーム分だけ回し、反転編隊は逆回りにする
            const float angle = Math::ToRadians(current->a / current->frames) * (enemy.scriptMirror ? -1.0f : 1.0f);
            const float c = std::cos(angle), s = std::sin(angle);
            const float vx = enemy.scriptVX;
            enemy.scriptVX = vx * c - enemy.scriptVY * s;
            enemy.scriptVY = vx * s + enemy.scriptVY * c;
        }
        enemy.x += enemy.scriptVX;
        if (current != nullptr && current->op == Sine) {
            enemy.y = enemy.scriptBaseY + std::sin(static_cast<float>(enemy.scriptCommandAge) *
                Math::TwoPi / current->c) * current->b * (enemy.scriptMirror ? -1.0f : 1.0f);
        } else {
            enemy.y += enemy.scriptVY;
        }

        // スクリプト終了後に停止したままだと画面に残り続けるため左へ離脱させる
        if (enemy.scriptPc >= script.commandCount && enemy.scriptVX == 0.0f && enemy.scriptVY == 0.0f) {
            enemy.scriptVX = -0.010f;
        }
        // 反転して進入側へ戻った敵はレール座標に変換する前に消す
        if (enemy.scriptPc >= script.commandCount && enemy.scriptVX > 0.0f && enemy.x > 2.8f) enemy.active = false;
        enemy.z = rail ? RailZFromScriptX(enemy.x) : ToRailZFromSideX(enemy.x);
        if (rail) {
            // Weave終了時の横位置を次の移動と発射へ引き継ぐ
            if (current && current->op == Weave)
                enemy.baseX = enemy.scriptWeaveOrigin + std::sin(enemy.scriptCommandAge * Math::TwoPi / current->b) * current->a;
            enemy.x = enemy.baseX;
        }

        // 上下へ去った敵は左端の消去に届かず枠を占め続けるため、画面外で消す
        if (std::abs(enemy.y) > ExitY) enemy.active = false;
    }

    /**
     * @brief 撃破された敵から自機へ弾を撃ち返す（HARDのみ）
     * @param shooter ゲーム本体
     * @param enemy 撃破された敵
     * @return なし
     */
    static void FireRevenge(SideScrollingShooter& shooter, const Enemy& enemy) {
        const int count = ScriptFor(enemy).revenge;
        if (count <= 0) return;
        FireCommand(shooter, enemy, {EnemyScript::FireFan, 0, static_cast<float>(count),
            12.0f * static_cast<float>(count - 1), 0.014f}, true);
    }

    /**
     * @brief 任意の敵の現在位置から、行動スクリプトの発射コマンドを1回実行する
     *
     * ボスの難易度別の追加弾幕など、スクリプト敵以外からも同じ弾幕を撃つために使う
     * @param shooter ゲーム本体
     * @param enemy 発射元の敵（3Dではxが横位置、zが奥行き）
     * @param revenge 撃ち返し弾なら緋色の小玉を使う
     * @param command 実行するFireRingまたはFireFan
     * @return なし
     */
    static void FireCommand(SideScrollingShooter& shooter, const Enemy& enemy, const EnemyScript::Command& command, bool revenge = false) {
        // 単発命令も同じ座標変換を使う
        FireCommands(shooter, enemy, {&command, 1}, revenge);
    }

    /**
     * @brief 発射元を複製して外観と弾道を一斉射の間だけ共有する
     * @param shooter ゲーム本体
     * @param enemy 発射元
     * @param commands 待機を含まない発射命令列
     * @param revenge 撃ち返し弾の初期外観を使う場合true
     * @return なし
     */
    static void FireCommands(SideScrollingShooter& shooter, const Enemy& enemy,
        EnemyScript::Definition commands, bool revenge = false) {
        // 横視点でも自機に重なる砲口からボスの追加斉射を生成しない
        if (enemy.type == 2 && !shooter.IsRailGameplayActive()) {
            bool nearby = false;
            shooter.ForEachPlayer([&] {
                nearby |= Hit(enemy.x, enemy.y, 0.25f, shooter.Player().m_playerX, shooter.Player().m_playerY, PlayerHitRadius2D);
            });
            if (nearby) return;
        }

        // 3Dでは横位置をbaseXへ移し、奥行きからスクリプト上の横位置を復元する
        Enemy origin = enemy;
        origin.scriptAngle = 0.0f;
        origin.scriptMirror = false;
        origin.shotStyle = {};
        origin.stack = 1;
        origin.shotShape = revenge ? 1 : 0;
        origin.shotColor = revenge ? 2 : 0;
        if (shooter.IsRailGameplayActive()) {
            origin.baseX = enemy.x;
            origin.x = ScriptXFromRailZ(enemy.z);
        }
        // 発射のたびに砲口の設定を引き継ぐ
        for (int i = 0; i < commands.commandCount; ++i) Begin(shooter, origin, commands.commands[i]);
    }

private:
    /**
     * @brief 敵のスクリプト番号から定義を取得する
     * @param enemy 対象の敵
     * @return 行動スクリプト（範囲外の番号は0番）
     */
    static const EnemyScript::Definition& ScriptFor(const Enemy& enemy) {
        const bool valid = enemy.scriptId >= 0 && enemy.scriptId < EnemyScript::ScriptCount;
        return EnemyScript::Scripts[valid ? enemy.scriptId : 0];
    }

    /**
     * @brief コマンド開始時の処理を行う
     * @param shooter ゲーム本体
     * @param enemy 実行する敵
     * @param command 開始するコマンド
     * @return 時間を使わずに次のコマンドへ進んだ場合true
     */
    static bool Begin(SideScrollingShooter& shooter, Enemy& enemy, const EnemyScript::Command& command) {
        using namespace EnemyScript;
        const float frames = static_cast<float>((std::max)(1, static_cast<int>(command.frames)));
        // 上下反転した敵はY方向と角度の符号を反転する
        const float flip = enemy.scriptMirror ? -1.0f : 1.0f;
        // 標的は狙うコマンドと3Dの発射だけで選ぶ（標的の選択順を進めるため不要な呼び出しはしない）
        const bool rail = shooter.IsRailGameplayActive();
        const bool targeted = command.op == Aim || command.op == FireFan || command.op == FireRandom || (rail && command.op == FireRing);
        const Vector3 target = targeted ? shooter.SelectEnemyShotTarget() : Vector3 {};
        // 3Dでは自機の奥行きを2Dの横位置へ読み替えて狙う
        const float aim = std::atan2(FromWorldY(target.y) - enemy.y,
            (rail ? ScriptXFromRailZ(target.z) : FromWorldX(target.x)) - enemy.x) / Math::DegreesToRadians;
        switch (command.op) {
        case Move:
            enemy.scriptVX = command.a;
            enemy.scriptVY = command.b * flip;
            return false;
        case MoveTo:
            enemy.scriptVX = (command.a - enemy.x) / frames;
            enemy.scriptVY = (command.b * flip - enemy.y) / frames;
            return false;
        case Aim:
            enemy.scriptVX = std::cos(Math::ToRadians(aim)) * command.a;
            enemy.scriptVY = std::sin(Math::ToRadians(aim)) * command.a;
            return false;
        case Curve:
            return false;
        case Sine:
            enemy.scriptVX = command.a;
            enemy.scriptVY = 0.0f;
            enemy.scriptBaseY = enemy.y;
            return false;
        case Weave:
            // 2Dでは時間を消費せず、3Dでは進行中の速度を保つ
            if (rail) {
                enemy.scriptWeaveOrigin = enemy.baseX;
                return false;
            }
            break;
        case FireRing: {
            const int count = static_cast<int>(command.a);
            Fire(shooter, enemy, target, command.op, count, (command.c + enemy.scriptAngle) * flip,
                360.0f / static_cast<float>((std::max)(1, count)), command.b);
            break;
        }
        case Turn:
            enemy.scriptAngle += command.a;
            break;
        case ShotLook:
            // 以降の発射に使う外観を保持する
            enemy.shotShape = static_cast<std::uint8_t>(command.a);
            enemy.shotColor = static_cast<std::uint8_t>(command.b);
            break;
        case ShotStyle:
            enemy.shotStyle.accel = command.a;
            enemy.shotStyle.curve = Math::ToRadians(command.b * flip);
            enemy.shotStyle.reaim = static_cast<int>(command.c);
            break;
        case ShotSplit:
            enemy.shotStyle.splitAfter = static_cast<std::uint16_t>(command.a);
            enemy.shotStyle.children = static_cast<std::uint8_t>(command.b);
            break;
        case ShotPattern:
            enemy.shotStyle.bounces = static_cast<std::uint8_t>(command.a);
            enemy.stack = static_cast<std::uint8_t>(command.b);
            break;
        case FireRandom:
            // 斉射番号とコマンド位置だけで乱数列を決め、プレビューと揃える
            Fire(shooter, enemy, target, command.op, static_cast<int>(command.a), rail ? 0.0f : aim, command.b, command.c,
                (std::max)(1u, ++enemy.randomVolley * 2654435761u + enemy.scriptPc - command.frames));
            break;
        case FireFan: {
            const int count = static_cast<int>(command.a);
            const float step = count > 1 ? command.b / static_cast<float>(count - 1) : 0.0f;
            Fire(shooter, enemy, target, command.op, count, rail ? -step * (count - 1) * 0.5f : aim - command.b * 0.5f, step, command.c);
            break;
        }
        case Repeat:
            // ponytail: ループ回数は敵ごとに1つだけ持つため、Repeatの入れ子はエディタ側で禁止している
            if (command.b <= 0.0f || enemy.scriptLoop < static_cast<int>(command.b)) {
                ++enemy.scriptLoop;
                enemy.scriptPc = static_cast<int>(command.a);
            } else {
                enemy.scriptLoop = 0;
                ++enemy.scriptPc;
            }
            enemy.scriptCommandAge = 0;
            return true;
        }
        ++enemy.scriptPc;
        enemy.scriptCommandAge = 0;
        return true;
    }

    /**
     * @brief 等間隔の角度で弾を撃つ
     * @param shooter ゲーム本体
     * @param enemy 発射元の敵（3Dではxがスクリプト上の2D横位置）
     * @param target 3Dで弾の面を向ける標的のワールド座標
     * @param op 発射パターン
     * @param count 弾数
     * @param startDegrees 1発目の角度（度）
     * @param stepDegrees 弾ごとの角度差、散弾の場合は角度幅（度）
     * @param speed 弾の速さ
     * @param seed 散弾の乱数種（通常弾は0）
     * @return なし
     */
    static void Fire(SideScrollingShooter& shooter, const Enemy& enemy, const Vector3& target, EnemyScript::Op op,
        int count, float startDegrees, float stepDegrees, float speed, unsigned seed = 0) {
        // 3Dでは横位置をレールX、2Dの横方向を奥行きにして発射する
        const bool rail = shooter.IsRailGameplayActive();
        const float x = rail ? enemy.baseX : enemy.x;
        const float z = rail ? RailZFromScriptX(enemy.x) : ToRailZFromSideX(enemy.x);
        if (count <= 0 || !shooter.CanSpawnEnemyProjectile(x, enemy.y, z)) return;
        // ワールド座標で自機への水平角と仰角を求める
        const float dx = target.x - ToWorldX(x), dy = target.y - ToWorldY(enemy.y), dz = target.z - z;
        const float yaw = rail ? std::atan2(dx, -dz) : 0.0f;
        const float pitch = rail ? std::atan2(dy, std::sqrt(dx * dx + dz * dz)) : 0.0f;
        const bool ring = rail && op == EnemyScript::FireRing;
        const float sideDepth = dz / RailDepthPerSideX, sideHeight = FromWorldY(dy);
        const float aimLength = std::sqrt(sideDepth * sideDepth + sideHeight * sideHeight);
        const bool random = seed != 0;
        const auto sample = [&seed] {
            // 上位16ビットを使うとJSでも同じ値に丸められる
            seed = seed * 1664525u + 1013904223u;
            return static_cast<float>(seed >> 16) / 65536.0f;
        };
        for (int i = 0; i < count; ++i) {
            const float offset = random ? sample() - 0.5f : static_cast<float>(i);
            const float radians = Math::ToRadians(startDegrees + stepDegrees * offset);
            const float baseSpeed = random ? speed * (0.75f + 0.5f * sample()) : speed;
            // 3Dの扇は水平角、散弾は水平角と仰角の両方に幅を持たせる
            Vector3 direction {std::cos(radians), std::sin(radians), 0.0f};
            if (ring) {
                // 従来の自機狙い弾の奥行き速度を保ち、正面で円を広げる
                if (aimLength > 0.001f)
                    direction = direction + Vector3 {dx, dy, dz} * (1.0f / aimLength);
            } else if (rail) {
                const float h = yaw + radians;
                const float v = random ? pitch + Math::ToRadians(stepDegrees * (sample() - 0.5f)) : pitch;
                const float horizontal = std::cos(v) * RailDepthPerSideX;
                direction = {std::sin(h) * horizontal, std::sin(v) * RailDepthPerSideX, -std::cos(h) * horizontal};
            }
            // 各方向の乱数を共有し、同じ向きに速度差のある列を撃つ
            for (int line = 0; line < enemy.stack; ++line) {
                const float launch = baseSpeed * (1.0f + 0.2f * line);
                Shot* shot = shooter.SpawnShotDirect(x, enemy.y, z,
                    (rail ? FromWorldX(direction.x) : direction.x) * launch,
                    (rail ? FromWorldY(direction.y) : direction.y) * launch, direction.z * launch, true, i, count, enemy.type == 2);
                // 発射時の設定をコピーし、後続コマンドから独立させる
                const auto& style = enemy.shotStyle;
                if (!shot) break;
                shot->shape = enemy.shotShape;
                shot->color = enemy.shotColor;
                shot->hitRadius = EnemyShotShapes[shot->shape].radius;
                if (style.accel || style.curve || style.reaim || style.splitAfter || ((!rail || enemy.type == 2) && style.bounces)) {
                    shot->style = style;
                    if (rail) shot->railDirection = direction * (launch < 0.0f ? -1.0f : 1.0f);
                    shot->scriptSpeed = shot->launchSpeed = std::abs(launch);
                    shot->scriptDirection = launch < 0.0f ? radians + Math::TwoPi * 0.5f : radians;
                }
            }
        }
        shooter.PlayBossMachineGunSound();
    }
};

/**
 * @brief ボスの移動と通常狙い弾間隔を制御する
 */
class SideScrollingShooter::BossEnemyBehavior final : public SideScrollingShooter::EnemyBehavior {
public:
    int Type() const override {
        return 2;
    }

    int MaxHp() const override {
        return SideScrollingShooter::BossMaxHp;
    }

    int MaxHpForStage(int stageIndex) const override {
        return stageIndex >= 2 ? SideScrollingShooter::BossMaxHp + 16 : MaxHp();
    }

    void Tick(SideScrollingShooter& shooter, Enemy& enemy) const override {
        if (shooter.IsRailGameplayActive()) {
            enemy.x = std::sin(enemy.age * 0.018f) * 0.34f;
            enemy.y = std::sin(enemy.age * 0.025f) * 0.36f;
            if (enemy.z <= 0.0f) {
                enemy.z = 48.0f;
            }
        } else {
            if (enemy.x > 0.70f) {
                enemy.x -= 0.008f;
            }
            enemy.z = ToRailZFromSideX(enemy.x);
            enemy.y = std::sin(enemy.age * 0.025f) * 0.48f;
        }
    }

    int AimedShotInterval() const override {
        return 42;
    }

    float AimedShotSpeed() const override {
        return 0.018f;
    }

    float RailAimedShotSpeed() const override {
        return 0.62f;
    }

    int AimedShotIntervalForStage(int stageIndex) const override {
        return stageIndex >= 2 ? 36 : AimedShotInterval();
    }

    float CollisionRadius(const Enemy&) const override {
        return 0.18f;
    }

    float CollisionRadius3D(const Enemy&) const override {
        return 1.6f;
    }

    float ShotHitRadius3D(const Enemy&) const override {
        return 1.5f;
    }
};
