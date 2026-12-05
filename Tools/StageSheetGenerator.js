// 敵出現シートと行動スクリプトのJSONからC++ヘッダを生成する
// ブラウザでは Tools/StageEditor.html から読み込み、Nodeでは単体のCLIとして動く
//   node Tools/StageSheetGenerator.js          JSONと.hが一致しているか検査する
//   node Tools/StageSheetGenerator.js --write  JSONから.hを再生成する
(function (exports) {
    "use strict";

    /** @brief 雑魚敵として配置できる敵構成種別（Stage::EnemyTypeの名前） */
    const EnemyTypes = [
        "BasicEnemy", "HeavyEnemy", "StraightShooterEnemy", "ArmoredEnemy",
        "CircleShooterEnemy", "SquareShooterEnemy", "DiveRusherEnemy",
        "MissileShooterEnemy", "LinkedLaserEnemy", "WallSecurityDroneEnemy", "ScriptedEnemy"
    ];
    /** @brief 敵構成種別の名前とStage::EnemyTypeの値の対応 */
    const EnemyTypeValues = {
        BasicEnemy: 0, HeavyEnemy: 1, StraightShooterEnemy: 3, ArmoredEnemy: 4, CircleShooterEnemy: 5,
        SquareShooterEnemy: 6, DiveRusherEnemy: 7, MissileShooterEnemy: 8, LinkedLaserEnemy: 9,
        WallSecurityDroneEnemy: 10, ScriptedEnemy: 11
    };
    const Difficulties = ["Easy", "Normal", "Hard"];
    /** @brief SideScrollingShooter::MaxChapterCount と同じチャプター数の上限 */
    const MaxChapterCount = 5;

    /**
     * @brief 出現規則の位置をSpawnSheet::Ruleの固定小数点へ変換する際の倍率と範囲
     *
     * C++側は sideX/40、railX/100、y/64、railZ をそのまま使う
     */
    const PackedFields = {
        sideX: { scale: 40, min: -128, max: 127 },
        railX: { scale: 100, min: -128, max: 127 },
        y: { scale: 64, min: -128, max: 127 },
        railZ: { scale: 1, min: 0, max: 255 }
    };

    /**
     * @brief JSONのコマンド名とC++のEnemyScript::Opの対応
     *
     * argsはC++側の引数a, b, cへ順に入れる値で、文字列はJSONのキー、数値は固定値を表す
     * WaitとFireAimedは既存のOpの組み合わせで表し、ゲーム側のコードを増やさない
     */
    const CommandSpecs = {
        Wait: { op: "Move", frames: true, args: [0, 0] },
        Move: { op: "Move", frames: true, args: ["vx", "vy"] },
        MoveTo: { op: "MoveTo", frames: true, args: ["x", "y"] },
        Aim: { op: "Aim", frames: true, args: ["speed"] },
        Curve: { op: "Curve", frames: true, args: ["degrees"] },
        Weave: { op: "Weave", frames: true, args: ["amplitude", "period"] },
        Sine: { op: "Sine", frames: true, args: ["vx", "amplitude", "period"] },
        FireRing: { op: "FireRing", frames: false, args: ["count", "speed", "angle"] },
        FireFan: { op: "FireFan", frames: false, args: ["count", "spread", "speed"] },
        FireAimed: { op: "FireFan", frames: false, args: [1, 0, "speed"] },
        ShotLook: { op: "ShotLook", frames: false, args: ["shape", "color"] },
        ShotSplit: { op: "ShotSplit", frames: false, args: ["delay", "children"] },
        ShotPattern: { op: "ShotPattern", frames: false, args: ["bounces", "stack"] },
        ShotStyle: { op: "ShotStyle", frames: false, args: ["accel", "curve", "reaim"] },
        FireRandom: { op: "FireRandom", frames: false, args: ["count", "spread", "speed"] },
        Turn: { op: "Turn", frames: false, args: ["angle"] },
        Repeat: { op: "Repeat", frames: false, args: ["target", "count"] }
    };

    /**
     * @brief 数値をC++のfloatリテラルへ変換する
     * @param value 変換する数値
     * @return 末尾にfを付けたリテラル文字列
     */
    function FloatLiteral(value) {
        const text = String(value);
        return (/[.e]/.test(text) ? text : text + ".0") + "f";
    }

    /**
     * @brief JSONのコマンドをC++のOpと引数a, b, cへ変換する
     * @param command JSONのコマンド
     * @param index 命令番号
     * @param commands 命令列
     * @return { op, frames, a, b, c }
     */
    function CompileCommand(command, index, commands) {
        const spec = CommandSpecs[command.op];
        const [a, b, c] = [0, 1, 2].map((i) => {
            const arg = spec.args[i];
            return arg === undefined ? 0 : (typeof arg === "string" ? command[arg] : arg);
        });
        // 外観命令を挿入しても散弾の乱数列が変わらないよう番号の差を格納する
        const offset = command.op === "FireRandom" ? commands.slice(0, index).filter(c => ["ShotLook", "ShotSplit", "ShotPattern"].includes(c.op)).length : 0;
        return { op: spec.op, frames: spec.frames ? command.frames : offset, a, b, c };
    }

    /**
     * @brief JSONのコマンドをC++のCommand初期化子1行へ変換する
     * @param command JSONのコマンド
     * @param index 命令番号
     * @param commands 命令列
     * @return 出力する1行
     */
    function CommandLine(command, index, commands) {
        const c = CompileCommand(command, index, commands);
        return `        {${c.op}, ${c.frames}, ${FloatLiteral(c.a)}, ${FloatLiteral(c.b)}, ${FloatLiteral(c.c)}}, // ${command.op}`;
    }

    /**
     * @brief 発射後の指定フレームの弾座標を求める
     * @param shot 発射時の弾
     * @param age 発射後の経過フレーム数
     * @param playerX 再発射時の自機X
     * @param playerY 再発射時の自機Y
     * @return ゲーム座標の{x, y}または{x, y, z}
     */
    function ShotPosition(shot, age, playerX = shot.playerX, playerY = shot.playerY) {
        const scale = shot.scale ?? 1;
        if (!shot.style) {
            const point = { x: shot.x + shot.vx * age * scale, y: shot.y + shot.vy * age * scale };
            if (shot.z !== undefined) point.z = shot.z + shot.vz * age * scale;
            return point;
        }

        // 順送りは前回の座標から進め、巻き戻し時は発射位置から再計算する
        let p = shot.motion;
        if (!p || age < p.age || p.playerX !== playerX || p.playerY !== playerY) {
            p = shot.motion = { z: shot.z, wx: shot.wx, wy: shot.wy, wz: shot.wz, x: shot.x, y: shot.y, age: 0, direction: shot.direction, speed: shot.speed, bounces: shot.bounces, playerX, playerY };
        }
        const rail = shot.rail;
        const { accel, curve, reaim } = shot.style;
        while (p.age < age) {
            ++p.age;
            // 指定時間だけ飛んで12フレーム止まり、発射時の速さで一度だけ自機へ向き直る
            if (reaim && p.age > reaim && p.age <= reaim + 12) continue;
            if (reaim && p.age === reaim + 13) {
                // ワールド座標の差から再照準時の3軸の方向を求める
                if (rail) {
                    const dx = (playerX - p.x) * rail.worldX, dy = (playerY - p.y) * rail.worldY, dz = rail.playerZ - p.z;
                    const length = Math.hypot(dx, dy, dz);
                    if (length > 0) {
                        const scale = rail.depthPerScriptX / length;
                        p.wx = dx * scale; p.wy = dy * scale; p.wz = dz * scale;
                    }
                } else p.direction = Math.atan2(playerY - p.y, playerX - p.x);
                p.speed = shot.speed;
            } else {
                // レール弾の旋回は正面の平面内で行う
                if (rail && curve) {
                    const c = Math.cos(curve), s = Math.sin(curve);
                    [p.wx, p.wy] = [c * p.wx - s * p.wy, s * p.wx + c * p.wy];
                } else p.direction += curve;
                if (accel) p.speed = Math.max(0.001, Math.min(0.12, p.speed + accel));
            }
            if (rail) {
                p.x += p.wx * p.speed * scale / rail.worldX;
                p.y += p.wy * p.speed * scale / rail.worldY;
                p.z += p.wz * p.speed * scale;
            } else {
                p.x += Math.cos(p.direction) * p.speed * scale;
                const dy = Math.sin(p.direction) * p.speed * scale;
                p.y += dy;
                // ponytail: 反射は2Dの上下端に限定し、3Dへ広げる場合はレール断面との交差で折り返す
                if (p.bounces && ((p.y >= 1.53 && dy > 0) || (p.y <= -1.62 && dy < 0))) {
                    p.y = 2 * (dy > 0 ? 1.53 : -1.62) - p.y;
                    p.direction = -p.direction;
                    --p.bounces;
                }
            }
        }
        return rail ? { x: p.x, y: p.y, z: p.z } : { x: p.x, y: p.y };
    }

    /**
     * @brief ScriptedEnemyBehavior::Step と同じ規則で2Dの行動スクリプトを実行する
     *
     * C++側を変えた場合はここも合わせ、EnemyScriptTests の一致検査で差を検出する
     * @param script 行動スクリプト（JSON）
     * @param startX 出現X
     * @param startY 出現Y
     * @param playerX 自機X（狙う方向に使う）
     * @param playerY 自機Y
     * @param maxFrames 実行する最大フレーム数
     * @param mirror 上下反転して実行するか
     * @param scale 道中の難易度別弾速倍率
     * @param rail 3Dの座標倍率と自機・敵のレール位置
     * @return { path: 各フレーム後の{x, y, pc}, shots: {frame, pc, x, y, vx, vy} }（pcはその時のコマンド番号）
     */
    function SimulateScript(script, startX, startY, playerX, playerY, maxFrames, mirror = false, rail = null, scale = 1) {
        // 編集途中の不正な弾数や待ち時間を展開する前に検証する
        ValidateScripts({ scripts: [script] });
        const commands = script.commands.map(CompileCommand);
        const e = { x: startX, y: startY, pc: 0, age: 0, loop: 0, vx: 0, vy: 0, baseY: 0, angle: 0 };
        const flip = mirror ? -1 : 1;
        const path = [];
        const shots = [];
        const toRadians = (degrees) => degrees * Math.PI / 180;
        let frame = 0;

        let lateral = rail?.startX, weaveOrigin = lateral;
        let delay = 0, children = 0, bounces = 0, stack = 1;
        let style = null, randomVolley = 0, shape = 0, color = 0;
        // 散弾はC++と同じ32ビット整数列から角度と速さを順番に取り出す
        const fire = (count, start, step, speed, seed = 0) => {
            // 自機に近いレール弾はゲームと同じワールド半径内で発射を抑止する
            if (rail && Math.hypot((rail.playerX - lateral) * rail.worldX,
                (playerY - e.y) * rail.worldY, rail.playerZ - rail.toZ(e.x)) <= rail.noFireDistance) return;
            const random = seed !== 0;
            const sample = () => {
                seed = (Math.imul(seed, 1664525) + 1013904223) >>> 0;
                return (seed >>> 16) / 65536;
            };
            for (let i = 0; i < count; ++i) {
                const r = toRadians(start + step * (random ? sample() - 0.5 : i));
                const launch = random ? speed * (0.75 + 0.5 * sample()) : speed;
                const shot = { frame, scale, bounces, delay, shape, color, pc: e.pc, x: e.x, y: e.y, vx: Math.cos(r) * launch, vy: Math.sin(r) * launch };
                if (style || delay || (!rail && bounces)) Object.assign(shot, { style: style || { accel: 0, curve: 0, reaim: 0 }, playerX, playerY, direction: launch < 0 ? r + Math.PI : r, speed: Math.abs(launch) });
                // 3Dではワールド座標で正面の輪または自機を中心とした水平の扇を作る
                if (rail) {
                    const z = rail.toZ(e.x);
                    const dx = (rail.playerX - lateral) * rail.worldX, dy = (playerY - e.y) * rail.worldY;
                    const dz = rail.playerZ - z, ring = commands[e.pc].op === "FireRing";
                    const yaw = Math.atan2(dx, -dz) + (ring ? 0 : r);
                    const pitch = Math.atan2(dy, Math.hypot(dx, dz)) + (random ? toRadians(step * (sample() - 0.5)) : 0);
                    const horizontal = Math.cos(pitch) * rail.depthPerScriptX;
                    // 輪の中心は従来の自機狙い弾と同じ奥行き速度で進む
                    const aimLength = Math.hypot(dz / rail.depthPerScriptX, dy / rail.worldY);
                    const scale = aimLength > 0.001 ? 1 / aimLength : 0;
                    const wx = ring ? dx * scale + Math.cos(r) : Math.sin(yaw) * horizontal;
                    const wy = ring ? dy * scale + Math.sin(r) : Math.sin(pitch) * rail.depthPerScriptX;
                    const wz = ring ? dz * scale : -Math.cos(yaw) * horizontal;
                    Object.assign(shot, { x: lateral, z, vx: wx * launch / rail.worldX,
                        vy: wy * launch / rail.worldY, vz: wz * launch });
                    if (shot.style) {
                        const sign = launch < 0 ? -1 : 1;
                        Object.assign(shot, { rail, playerX: rail.playerX, wx: wx * sign, wy: wy * sign, wz: wz * sign });
                    }
                }
                // 段ごとに発射速度だけを変え、親が消えた時点から子の軌道を描く
                for (let line = 0; line < stack; ++line) {
                    const factor = 1 + 0.2 * line;
                    const parent = { ...shot, vx: shot.vx * factor, vy: shot.vy * factor };
                    if (rail) parent.vz = shot.vz * factor;
                    if (shot.style) parent.speed *= factor;
                    shots.push(parent);
                    if (!delay) continue;
                    // 画面外で消えた親から子を生成しない
                    let point, culled;
                    for (let age = 1; age <= delay; ++age) {
                        point = ShotPosition(parent, age);
                        culled = rail ? point.z < 0 || point.z > 60 || Math.abs(point.x) > (rail.maxX ?? 1.2) ||
                            point.y < (rail.minY ?? -1.05) || point.y > (rail.maxY ?? 1.15) :
                            Math.abs(point.x) > 2.25 || point.y < -1.87 || point.y > 1.78;
                        if (culled) break;
                    }
                    if (culled || (rail && Math.hypot((rail.playerX - point.x) * rail.worldX,
                        (playerY - point.y) * rail.worldY, rail.playerZ - point.z) <= rail.noFireDistance)) continue;
                    const p = parent.motion;
                    for (let k = 0; k < children; ++k) {
                        const a = toRadians(-20 + 40 * k / (children - 1));
                        const direction = p.direction + a, speed = p.speed;
                        const child = { ...parent, ...point, direction, speed, motion: null, delay: 0,
                            birthAge: delay, frame: frame + delay, bounces: p.bounces,
                            vx: Math.cos(direction) * speed, vy: Math.sin(direction) * speed };
                        if (rail) {
                            child.wx = p.wx * Math.cos(a) - p.wz * Math.sin(a);
                            child.wy = p.wy;
                            child.wz = p.wx * Math.sin(a) + p.wz * Math.cos(a);
                            child.vx = child.wx * speed / rail.worldX;
                            child.vy = p.wy * speed / rail.worldY;
                            child.vz = child.wz * speed;
                        }
                        shots.push(child);
                    }
                }
            }
        };

        // コマンド開始時の処理を行い、時間を使わずに進んだ場合trueを返す
        const begin = (command) => {
            const frames = Math.max(1, command.frames);
            const aim = command.op === "Aim" || command.op === "FireFan" || command.op === "FireRandom" ?
                Math.atan2(playerY - e.y, playerX - e.x) * 180 / Math.PI : 0;
            switch (command.op) {
            case "Move": e.vx = command.a; e.vy = command.b * flip; return false;
            case "MoveTo": e.vx = (command.a - e.x) / frames; e.vy = (command.b * flip - e.y) / frames; return false;
            case "Aim": e.vx = Math.cos(toRadians(aim)) * command.a; e.vy = Math.sin(toRadians(aim)) * command.a; return false;
            case "Curve": return false;
            case "Weave":
                if (rail) { weaveOrigin = lateral; return false; }
                break;
            case "Sine": e.vx = command.a; e.vy = 0; e.baseY = e.y; return false;
            case "FireRing": fire(Math.trunc(command.a), (command.c + e.angle) * flip, 360 / Math.max(1, Math.trunc(command.a)), command.b); break;
            case "Turn": e.angle += command.a; break;
            case "ShotLook": shape = command.a; color = command.b; break;
            case "ShotSplit": delay = command.a; children = command.b; break;
            case "ShotPattern": bounces = command.a; stack = command.b; break;
            case "ShotStyle":
                style = command.a || command.b || command.c ?
                    { accel: command.a, curve: toRadians(command.b * flip), reaim: command.c } : null;
                break;
            case "FireRandom":
                fire(command.a, rail ? 0 : aim, command.b, command.c, ((Math.imul(++randomVolley, 2654435761) + e.pc - command.frames) >>> 0) || 1);
                break;
            case "FireFan": {
                const count = Math.trunc(command.a);
                fire(count, rail ? (count > 1 ? -command.b * 0.5 : 0) : aim - command.b * 0.5, count > 1 ? command.b / (count - 1) : 0, command.c);
                break;
            }
            case "Repeat":
                if (command.b <= 0 || e.loop < Math.trunc(command.b)) { ++e.loop; e.pc = Math.trunc(command.a); }
                else { e.loop = 0; ++e.pc; }
                e.age = 0;
                return true;
            }
            ++e.pc;
            e.age = 0;
            return true;
        };

        // 画面左端を越えて消えるまでフレームを進める
        for (; frame < maxFrames; ++frame) {
            for (let executed = 0; e.pc < commands.length && executed < 16; ++executed) {
                const command = commands[e.pc];
                if (e.age === 0 && begin(command)) continue;
                if (e.age < command.frames) { ++e.age; break; }
                ++e.pc;
                e.age = 0;
            }
            const current = e.pc < commands.length && e.age > 0 ? commands[e.pc] : null;
            // 2Dとレールで共通のスクリプト速度を移動前に回す
            if (current?.op === "Curve") {
                const angle = toRadians(current.a / current.frames * flip);
                const c = Math.cos(angle), s = Math.sin(angle);
                [e.vx, e.vy] = [e.vx * c - e.vy * s, e.vx * s + e.vy * c];
            }
            e.x += e.vx;
            if (current && current.op === "Sine") e.y = e.baseY + Math.sin(e.age * 2 * Math.PI / current.c) * current.b * flip;
            else e.y += e.vy;
            if (e.pc >= commands.length && e.vx === 0 && e.vy === 0) e.vx = -0.010;
            // 横揺れの終点を次のコマンドの発射位置へ引き継ぐ
            if (rail && current?.op === "Weave") lateral = weaveOrigin + Math.sin(e.age * 2 * Math.PI / current.b) * current.a;
            path.push(rail ? { x: lateral, y: e.y, z: rail.toZ(e.x), pc: e.pc } : { x: e.x, y: e.y, pc: e.pc });
            // C++のScriptedEnemyBehavior::ExitYと同じく、上下へ去った敵も消す
            if (e.x < -2.6 || Math.abs(e.y) > 2.2 || (e.pc >= commands.length && e.vx > 0 && e.x > 2.8)) break;
        }
        return { path, shots };
    }

    /** @brief JSとC++の実行結果の一致検査に使う、全コマンドを含むスクリプト */
    const ParityScript = {
        name: "Parity", hp: 1, score: 0, commands: [
            { op: "MoveTo", frames: 30, x: 1.5, y: 0.6 },
            { op: "FireFan", count: 5, spread: 60, speed: 0.02 },
            { op: "Wait", frames: 10 },
            { op: "Repeat", target: 1, count: 1 },
            { op: "ShotLook", shape: 3, color: 5 },
            { op: "ShotStyle", accel: -0.01, curve: 7, reaim: 3 },
            { op: "FireRandom", count: 4, spread: 100, speed: 0.03 },
            { op: "Repeat", target: 6, count: 1 },
            { op: "Aim", frames: 20, speed: 0.015 },
            { op: "Sine", frames: 60, vx: -0.01, amplitude: 0.25, period: 30 },
            { op: "FireRing", count: 6, speed: 0.01, angle: 15 },
            { op: "Turn", angle: 20 },
            { op: "FireRing", count: 3, speed: 0.012, angle: 15 },
            { op: "ShotStyle", accel: 0.01, curve: -5, reaim: 0 },
            { op: "FireAimed", speed: 0.03 },
            { op: "ShotStyle", accel: 0, curve: 0, reaim: 0 },
            { op: "FireAimed", speed: 0.03 },
            { op: "ShotPattern", bounces: 1, stack: 2 },
            { op: "ShotSplit", delay: 17, children: 3 },
            { op: "FireRing", count: 1, speed: 0.11, angle: 70 },
            { op: "Move", frames: 0, vx: -0.03, vy: 0.002 },
            { op: "Curve", frames: 12, degrees: 30 }
        ]
    };

    /**
     * @brief ParityScriptのJS実行結果をC++テスト用ヘッダとして出力する
     * @return ヘッダファイルの内容
     */
    function GenerateParity() {
        // 上下反転も同時に検証するため反転して実行する
        const start = [2.8, -0.3, -0.72, 0.0];
        const result = SimulateScript(ParityScript, ...start, 1000, true);
        const ages = [3, 4, 15, 16, 17, 20], reaimPlayerY = 0.75;
        const f = (v) => FloatLiteral(Number(v.toPrecision(7)));
        return `#pragma once

// 自動生成ファイル: node Tools/StageSheetGenerator.js --write で再生成する
// エディターのプレビュー(SimulateScript)の結果で、EnemyScriptTests がC++の実行結果と一致するか検証する

namespace EnemyScript::Parity {
    inline constexpr Command Commands[] = {
${ParityScript.commands.map(CommandLine).join("\n")}
    };
    inline constexpr int CommandCount = ${ParityScript.commands.length};
    inline constexpr float StartX = ${f(start[0])}, StartY = ${f(start[1])}, PlayerX = ${f(start[2])}, PlayerY = ${f(start[3])};
    inline constexpr bool Mirror = true;
    /** @brief 各フレーム実行後の敵座標 { x, y } */
    inline constexpr float Path[][2] = {
${result.path.map((p) => `        {${f(p.x)}, ${f(p.y)}},`).join("\n")}
    };
    /** @brief 発射順の弾 { x, y, vx, vy, shape, color } */
    inline constexpr float Shots[][6] = {
${result.shots.filter(s => !s.birthAge).map((s) => `        {${f(s.x)}, ${f(s.y)}, ${f(s.vx)}, ${f(s.vy)}, ${s.shape}, ${s.color}},`).join("\n")}
    };
    // 発射後に自機を移動し、停止の前後と再発射後の座標を比較する
    inline constexpr float ReaimPlayerY = ${f(reaimPlayerY)};
    inline constexpr int Ages[] = {${ages.join(", ")}};
    inline constexpr float Positions[][${ages.length}][2] = {
${result.shots.map((s) => "        {" + ages.map((age) => {
    if (age < (s.birthAge || 0) || (s.delay && age >= s.delay)) return "{999.0f, 999.0f}";
    const p = ShotPosition(s, age - (s.birthAge || 0), start[2], reaimPlayerY);
    return `{${f(p.x)}, ${f(p.y)}}`;
}).join(", ") + "},").join("\n")}
    };
}
`;
    }

    /**
     * @brief 行動スクリプト一覧を検証する
     * @param scripts EnemyScripts.jsonの内容
     * @return なし（不正な場合は例外を投げる）
     */
    function ValidateScripts(scripts) {
        const fail = (message) => { throw new Error(`EnemyScripts: ${message}`); };
        if (!Array.isArray(scripts.scripts) || scripts.scripts.length === 0) fail("scriptsが空");
        if (scripts.scripts.length > 255) fail("スクリプトは255個まで");
        const names = new Set();
        scripts.scripts.forEach((script) => {
            // スクリプト全体の値を検証する
            if (!/^[A-Za-z_]\w*$/.test(script.name || "")) fail(`名前 ${script.name} は英数字と_のみ`);
            if (names.has(script.name)) fail(`名前 ${script.name} が重複`);
            names.add(script.name);
            if (!Number.isInteger(script.hp) || script.hp < 1) fail(`${script.name}: hpが不正`);
            if (!Number.isInteger(script.score) || script.score < 0) fail(`${script.name}: scoreが不正`);
            if (script.revenge !== undefined && (!Number.isInteger(script.revenge) || script.revenge < 0 || script.revenge > 16)) {
                fail(`${script.name}: revengeは0から16の整数`);
            }

            // コマンドごとの値を検証する
            script.commands.forEach((command, i) => {
                const at = `${script.name}のコマンド${i}`;
                const spec = CommandSpecs[command.op];
                if (!spec) fail(`${at}: ${command.op} は未対応`);
                if (spec.frames && (!Number.isInteger(command.frames) || command.frames < 0 || command.frames > 65535)) {
                    fail(`${at}: framesは0から65535の整数`);
                }
                for (const key of spec.args.filter((a) => typeof a === "string")) {
                    if (!Number.isFinite(command[key])) fail(`${at}: ${key}が不正`);
                }
                if (["MoveTo", "Curve"].includes(command.op) && command.frames < 1) fail(`${at}: ${command.op}のframesは1以上`);
                if (spec.args.includes("period") && command.period <= 0) fail(`${at}: periodは正の値`);
                if (spec.args.includes("count") && command.op !== "Repeat" &&
                    (!Number.isInteger(command.count) || command.count < 1 || command.count > 64)) {
                    fail(`${at}: countは1から64の整数`);
                }
                if (command.op === "ShotSplit" && (!Number.isInteger(command.delay) || command.delay < 0 ||
                    command.delay > 65535 || !Number.isInteger(command.children) || command.children < 2 || command.children > 6))
                    fail(`${at}: 分裂までの時間は0～65535F、子弾は2～6発`);
                if (command.op === "ShotPattern" && (!Number.isInteger(command.bounces) || command.bounces < 0 ||
                    command.bounces > 6 || !Number.isInteger(command.stack) || command.stack < 1 || command.stack > 6))
                    fail(`${at}: 反射は0～6回、段数は1～6`);
                if (command.op === "ShotLook" && [command.shape, command.color].some(v => !Number.isInteger(v) || v < 0 || v > 5))
                    fail(`${at}: shapeとcolorは0から5の整数`);
                if (command.op === "ShotStyle" && (Math.abs(command.accel) > 0.12 || Math.abs(command.curve) > 180 ||
                    !Number.isInteger(command.reaim) || command.reaim < 0 || command.reaim > 65535)) {
                    fail(`${at}: accelは±0.12、curveは±180度、reaimは0から65535の整数`);
                }
                if (command.op === "FireRandom" && (command.spread < 0 || command.spread > 360 ||
                    command.speed <= 0 || command.speed > 0.12)) fail(`${at}: spreadは0から360度、speedは0より大きく0.12以下`);
                if (command.op === "Repeat") {
                    if (!Number.isInteger(command.target) || command.target < 0 || command.target >= i) {
                        fail(`${at}: targetは自分より前のコマンド番号`);
                    }
                    if (!Number.isInteger(command.count) || command.count < 0) fail(`${at}: countは0以上の整数（0は無限）`);
                    // ゲーム側のループ回数は1つしかないためRepeatの入れ子を禁止する
                    if (script.commands.slice(command.target, i).some((c) => c.op === "Repeat")) {
                        fail(`${at}: Repeatの範囲に別のRepeatがある（入れ子は未対応）`);
                    }
                }
            });
        });
    }

    /**
     * @brief 行動スクリプト一覧からC++ヘッダの文字列を生成する
     * @param scripts EnemyScripts.jsonの内容
     * @return ヘッダファイルの内容
     */
    function GenerateScripts(scripts) {
        ValidateScripts(scripts);
        const lines = [];
        const definitions = [];

        // スクリプトごとのコマンド配列を出力する
        scripts.scripts.forEach((script) => {
            if (script.commands.length === 0) {
                definitions.push(`        {nullptr, 0, ${script.hp}, ${script.score}, ${script.revenge || 0}},`);
                return;
            }
            lines.push(`    inline constexpr Command ${script.name}Commands[] = {`);
            lines.push(...script.commands.map(CommandLine));
            lines.push("    };");
            definitions.push(`        {${script.name}Commands, ${script.commands.length}, ${script.hp}, ${script.score}, ${script.revenge || 0}},`);
        });

        return `#pragma once

// 自動生成ファイル: 直接編集せず EnemyScripts.json を Tools/StageEditor.html で編集すること
// CommandとDefinitionの定義は SideScrollingShooterEnemies.h にある

namespace EnemyScript {
${lines.join("\n")}

    /** @brief スクリプト番号順の行動スクリプト一覧 */
    inline constexpr Definition Scripts[] = {
${definitions.join("\n")}
    };
    inline constexpr int ScriptCount = ${scripts.scripts.length};
}
`;
    }

    /**
     * @brief シートの内容を検証する
     * @param sheet 検証するシート
     * @param scriptNames スクリプト番号順のスクリプト名
     * @return なし（不正な場合は例外を投げる）
     */
    function ValidateSheet(sheet, scriptNames) {
        const fail = (message) => { throw new Error(`Stage${sheet.stage}${sheet.difficulty}: ${message}`); };
        // シート全体の値を検証する
        if (!Number.isInteger(sheet.stage) || sheet.stage < 1) fail("stageが不正");
        if (!Difficulties.includes(sheet.difficulty)) fail("difficultyが不正");
        if (!Number.isInteger(sheet.chapterLength) || sheet.chapterLength <= 0 || sheet.chapterLength > 65535) {
            fail("chapterLengthは1から65535の整数");
        }
        if (!Array.isArray(sheet.chapters) || sheet.chapters.length === 0) fail("chaptersが空");
        if (sheet.chapters.length > MaxChapterCount) fail(`チャプターは${MaxChapterCount}個まで`);
        // Stage5は第2部への切り替えとトンネル演出がチャプター3を終わりとして作られている
        if (sheet.stage === 5 && sheet.chapters.length !== 3) fail("Stage5は3チャプター固定");
        const ruleCount = sheet.chapters.reduce((n, c) => n + c.rules.length, 0);
        if (ruleCount === 0 || ruleCount > 255) fail("出現規則は全チャプター合計で1から255件");

        // 出現規則ごとの値を検証する
        sheet.chapters.forEach((chapter, ci) => {
            if (/[\r\n]/.test(chapter.comment || "")) fail(`チャプター${ci + 1}のコメントに改行がある`);
            chapter.rules.forEach((rule, ri) => {
                const at = `チャプター${ci + 1}の規則${ri + 1}`;
                if (!EnemyTypes.includes(rule.type)) fail(`${at}: 敵種別 ${rule.type} は未対応`);
                if (rule.type === "ScriptedEnemy" && !scriptNames.includes(rule.script)) {
                    fail(`${at}: スクリプト ${rule.script || "(未選択)"} が見つからない`);
                }
                if (!Number.isInteger(rule.firstFrame) || rule.firstFrame < 0 || rule.firstFrame > 65535) fail(`${at}: firstFrameが不正`);
                if (!Number.isInteger(rule.interval) || rule.interval < 0 || rule.interval > 65535) fail(`${at}: intervalが不正`);
                if (rule.count !== undefined && (!Number.isInteger(rule.count) || rule.count < 0 || rule.count > 255)) {
                    fail(`${at}: countは0から255の整数（0は繰り返し続ける）`);
                }
                for (const [key, field] of Object.entries(PackedFields)) {
                    const packed = Math.round(rule[key] * field.scale);
                    if (!Number.isFinite(rule[key]) || packed < field.min || packed > field.max) {
                        fail(`${at}: ${key}は${field.min / field.scale}から${field.max / field.scale}の範囲`);
                    }
                }
            });
        });
    }

    /**
     * @brief シートからC++ヘッダの文字列を生成する
     * @param sheet 生成元のシート
     * @param scriptNames スクリプト番号順のスクリプト名
     * @return ヘッダファイルの内容
     */
    function GenerateSheet(sheet, scriptNames) {
        ValidateSheet(sheet, scriptNames);
        const name = `Stage${sheet.stage}${sheet.difficulty}`;
        const label = sheet.difficulty.toUpperCase();
        const lines = [];
        const chapterFirstRule = [0];

        // チャプター順に出現規則を1つの配列へ並べ、各チャプターの先頭番号を記録する
        sheet.chapters.forEach((chapter, ci) => {
            lines.push(`        // チャプター${ci + 1}${chapter.comment ? `: ${chapter.comment}` : ""}`);
            chapter.rules.forEach((r) => {
                const flags = [r.randomPosition && "RandomPosition", r.mirror && "MirrorY"].filter(Boolean).join(" | ") || "0";
                const scriptId = r.type === "ScriptedEnemy" ? scriptNames.indexOf(r.script) : 0;
                const packed = Object.entries(PackedFields).map(([key, field]) => Math.round(r[key] * field.scale));
                lines.push(`        {${EnemyTypeValues[r.type]}, ${flags}, ${scriptId}, ${r.count || 0}, ` +
                    `${r.firstFrame}, ${r.interval}, ${packed.join(", ")}}, // ${r.type === "ScriptedEnemy" ? r.script : r.type}`);
            });
            chapterFirstRule.push(chapterFirstRule[ci] + chapter.rules.length);
        });

        return `#pragma once

// 自動生成ファイル: 直接編集せず Stage${sheet.stage}EnemySheet${sheet.difficulty}.json を Tools/StageEditor.html で編集すること

#include "../Common/StageDefinition.h"

/**
 * @brief ${label}用のStage${sheet.stage}敵出現シート
 *
 * Ruleは { 敵構成種別, フラグ, スクリプト番号, 出現回数, 開始フレーム, 出現間隔,
 * 2D出現X(1/40), レール出現X(1/100), 出現Y(1/64), レール出現Z } の順で指定する
 */
namespace SpawnSheet {
    inline constexpr Rule ${name}Rules[] = {
${lines.join("\n")}
    };
    inline constexpr std::uint8_t ${name}ChapterFirstRule[] = {${chapterFirstRule.join(", ")}};
    inline constexpr Sheet ${name} {${name}Rules, ${name}ChapterFirstRule, ${sheet.chapterLength}, ${sheet.chapters.length}};
}
`;
    }

    exports.EnemyTypes = EnemyTypes;
    exports.Difficulties = Difficulties;
    exports.CommandSpecs = CommandSpecs;
    exports.GenerateScripts = GenerateScripts;
    exports.GenerateSheet = GenerateSheet;
    exports.SimulateScript = SimulateScript;
    exports.ShotPosition = ShotPosition;

    // Nodeから直接実行された場合は全シートを検査または再生成する
    if (typeof require !== "undefined" && typeof module !== "undefined" && require.main === module) {
        const fs = require("fs");
        const path = require("path");
        const stagesDir = path.join(__dirname, "..", "Presentation", "Gameplay", "Stages");
        const write = process.argv.includes("--write");
        let mismatches = 0;

        // 生成結果と既存の.hを比べ、--writeなら書き換える
        const check = (jsonPath, generate, headerPath = jsonPath.replace(/\.json$/, ".h")) => {
            const expected = generate(jsonPath && JSON.parse(fs.readFileSync(jsonPath, "utf8")));
            const actual = fs.existsSync(headerPath) ? fs.readFileSync(headerPath, "utf8").replace(/\r\n/g, "\n") : "";
            if (actual === expected) return;
            if (write) {
                fs.writeFileSync(headerPath, expected.replace(/\n/g, "\r\n"));
                console.log(`generated ${path.relative(stagesDir, headerPath)}`);
            } else {
                console.error(`out of date: ${path.relative(stagesDir, headerPath)}`);
                ++mismatches;
            }
        };

        // スクリプト名はシートの生成で番号へ変換するため先に読み込む
        const scriptsPath = path.join(stagesDir, "Common", "EnemyScripts.json");
        const scriptNames = JSON.parse(fs.readFileSync(scriptsPath, "utf8")).scripts.map((s) => s.name);
        check(scriptsPath, GenerateScripts);
        check(null, GenerateParity, path.join(__dirname, "..", "Tests", "EnemyScriptParity.h"));
        for (const dir of fs.readdirSync(stagesDir)) {
            const fullDir = path.join(stagesDir, dir);
            if (!fs.statSync(fullDir).isDirectory()) continue;
            for (const file of fs.readdirSync(fullDir).filter((f) => /EnemySheet\w+\.json$/.test(f))) {
                check(path.join(fullDir, file), (sheet) => GenerateSheet(sheet, scriptNames));
            }
        }
        process.exit(mismatches === 0 ? 0 : 1);
    }
})(typeof module !== "undefined" ? module.exports : (window.StageSheetGenerator = {}));
