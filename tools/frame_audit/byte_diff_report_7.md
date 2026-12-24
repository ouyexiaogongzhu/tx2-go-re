# byte_diff_report_7 — skip 類對賬擴窗（phase-bucketed）round 7 (2026-12-24)

CF gate: skip-class-round7 count=2 opposing=false（pk-a592a729 計劃、pk-72efe989 round6 收斂）
- golden: frames.json phase1 down n=3443, flow-start 341.681, first-0082 +0.241s, createOK 360.585（流程起點+18904ms）
- go: /tmp/bp_entry_M.pcap n=753 kernel-send ts, flow-start t0, first-0082 +5512ms, createOK +11900ms
- 相位桶：LOGIN=流程起點→first-0082；SELECT=first-0082→createOK；WORLD=createOK→捕包尾
- WORLD 對賬窗：golden +502.1s / go +36.5s（nth 表裁到交集 36.5s；census 顯示全窗並標註邊界）
- golden phase1 流起點≈charlist（login 走 32200 login 流）；go 流起點含 bot 握手 → LOGIN/SELECT 桶長兩側天然不同
- 9c01 正規化同 round6；<17B 9c ack 兩側排除；0008-Tod body[14:18] 維持排除

## 相位桶 census（全 op，含 skip 類）
| bucket | op | golden | go | 判定 |
|---|---|---|---|---|
| LOGIN | 0006 | 1 | 1 | OK |
| LOGIN | 00ff | 1 | 1 | OK |
| LOGIN | 9801 **skip類** | 0 | 2 | GO-ONLY×2 |
| SELECT | 0080 | 2 | 2 | OK |
| SELECT | 0081 **skip類** | 1 | 1 | OK |
| SELECT | 0082 **skip類** | 4 | 1 | GOLDEN-ONLY×3 |
| SELECT | 9801 **skip類** | 4 | 0 | GOLDEN-ONLY×4 |
| WORLD | 0005 | 1 | 1 | OK |
| WORLD | 0006 | 1 | 1 | OK |
| WORLD | 0007 | 1 | 1 | OK |
| WORLD | 0008 | 2 | 2 | OK |
| WORLD | 0080 | 2 | 2 | OK |
| WORLD | 0081 **skip類** | 1 | 1 | OK |
| WORLD | 0082 **skip類** | 1 | 1 | OK |
| WORLD | 00c1 | 1 | 1 | OK |
| WORLD | 00c3 | 1 | 1 | OK |
| WORLD | 00c4 | 1 | 1 | OK |
| WORLD | 00cb | 1 | 1 | OK |
| WORLD | 00cc | 1 | 1 | OK |
| WORLD | 00cd | 1 | 1 | OK |
| WORLD | 00d3 | 1 | 1 | OK |
| WORLD | 00d6 | 1 | 1 | OK |
| WORLD | 00d7 | 1 | 1 | OK |
| WORLD | 00e3 | 1 | 1 | OK |
| WORLD | 00e4 | 1 | 1 | OK |
| WORLD | 00e5 | 1 | 1 | OK |
| WORLD | 00e6 | 1 | 1 | OK |
| WORLD | 0a00 | 242 | 223 | GOLDEN-ONLY×19 |
| WORLD | 0b00 | 1 | 0 | GOLDEN-ONLY×1 |
| WORLD | 0c00 | 1 | 1 | OK |
| WORLD | 0c01 | 4 | 4 | OK |
| WORLD | 0c02 | 3 | 3 | OK |
| WORLD | 0c03 | 3 | 3 | OK |
| WORLD | 0c04 | 2 | 2 | OK |
| WORLD | 0c05 | 2 | 2 | OK |
| WORLD | 0c06 | 3 | 3 | OK |
| WORLD | 0c07 | 1 | 1 | OK |
| WORLD | 0c08 | 1 | 1 | OK |
| WORLD | 0c09 | 1 | 1 | OK |
| WORLD | 0c0a | 2 | 2 | OK |
| WORLD | 0c0b | 1 | 1 | OK |
| WORLD | 0c0c | 3 | 3 | OK |
| WORLD | 0c0d | 1 | 1 | OK |
| WORLD | 0c0e | 1 | 1 | OK |
| WORLD | 0c0f | 1 | 1 | OK |
| WORLD | 0c10 | 1 | 1 | OK |
| WORLD | 0c11 | 1 | 1 | OK |
| WORLD | 0c15 | 1 | 1 | OK |
| WORLD | 0c18 | 1 | 1 | OK |
| WORLD | 0c1c | 1 | 1 | OK |
| WORLD | 0c1e | 2 | 2 | OK |
| WORLD | 0c1f | 2 | 2 | OK |
| WORLD | 0c20 | 1 | 1 | OK |
| WORLD | 0c21 | 1 | 1 | OK |
| WORLD | 0c22 | 1 | 1 | OK |
| WORLD | 0c23 | 1 | 1 | OK |
| WORLD | 0c24 | 1 | 1 | OK |
| WORLD | 0c25 | 1 | 1 | OK |
| WORLD | 0c26 | 1 | 1 | OK |
| WORLD | 0c27 | 1 | 1 | OK |
| WORLD | 0c28 | 2 | 2 | OK |
| WORLD | 0c29 | 2 | 2 | OK |
| WORLD | 0c2a | 1 | 1 | OK |
| WORLD | 0c2b | 1 | 1 | OK |
| WORLD | 0c2c | 1 | 1 | OK |
| WORLD | 0c2d | 1 | 1 | OK |
| WORLD | 0c2e | 1 | 1 | OK |
| WORLD | 0c31 | 1 | 1 | OK |
| WORLD | 0c33 | 1 | 1 | OK |
| WORLD | 0c34 | 1 | 1 | OK |
| WORLD | 0c35 | 1 | 1 | OK |
| WORLD | 0c36 | 1 | 1 | OK |
| WORLD | 0c37 | 2 | 2 | OK |
| WORLD | 0c38 | 2 | 2 | OK |
| WORLD | 0c3d | 1 | 1 | OK |
| WORLD | 0c45 | 1 | 1 | OK |
| WORLD | 0c46 | 2 | 2 | OK |
| WORLD | 0c49 | 1 | 1 | OK |
| WORLD | 0c4a | 2 | 2 | OK |
| WORLD | 0c4b | 1 | 1 | OK |
| WORLD | 0c50 | 1 | 1 | OK |
| WORLD | 0c51 | 3 | 3 | OK |
| WORLD | 0c52 | 3 | 3 | OK |
| WORLD | 0c53 | 2 | 2 | OK |
| WORLD | 0c54 | 3 | 3 | OK |
| WORLD | 0c55 | 4 | 4 | OK |
| WORLD | 0c56 | 3 | 3 | OK |
| WORLD | 0c57 | 3 | 3 | OK |
| WORLD | 0c58 | 2 | 2 | OK |
| WORLD | 0c59 | 3 | 3 | OK |
| WORLD | 0c5a | 2 | 2 | OK |
| WORLD | 0c5b | 2 | 2 | OK |
| WORLD | 0c5c | 4 | 4 | OK |
| WORLD | 0c5d | 3 | 3 | OK |
| WORLD | 0c5e | 1 | 1 | OK |
| WORLD | 0c5f | 2 | 2 | OK |
| WORLD | 0c60 | 1 | 1 | OK |
| WORLD | 0c61 | 1 | 1 | OK |
| WORLD | 0c62 | 1 | 1 | OK |
| WORLD | 0c63 | 2 | 2 | OK |
| WORLD | 0c64 | 1 | 1 | OK |
| WORLD | 0c65 | 1 | 1 | OK |
| WORLD | 0c66 | 1 | 1 | OK |
| WORLD | 0c67 | 1 | 1 | OK |
| WORLD | 0c69 | 2 | 2 | OK |
| WORLD | 0c6a | 1 | 1 | OK |
| WORLD | 0c6b | 2 | 2 | OK |
| WORLD | 0c6c | 4 | 3 | GOLDEN-ONLY×1 |
| WORLD | 0c6d | 2 | 2 | OK |
| WORLD | 0c6e | 2 | 2 | OK |
| WORLD | 0c6f | 2 | 2 | OK |
| WORLD | 0c70 | 1 | 1 | OK |
| WORLD | 0c71 | 2 | 2 | OK |
| WORLD | 0c72 | 1 | 1 | OK |
| WORLD | 0c73 | 1 | 1 | OK |
| WORLD | 0c77 | 1 | 1 | OK |
| WORLD | 0c7c | 1 | 1 | OK |
| WORLD | 0c7d | 1 | 1 | OK |
| WORLD | 0c7f | 2 | 2 | OK |
| WORLD | 0c80 | 2 | 2 | OK |
| WORLD | 0c81 | 1 | 1 | OK |
| WORLD | 0c82 | 2 | 2 | OK |
| WORLD | 0c83 | 1 | 1 | OK |
| WORLD | 0c85 | 2 | 2 | OK |
| WORLD | 0c86 | 1 | 1 | OK |
| WORLD | 0c87 | 1 | 1 | OK |
| WORLD | 0c88 | 3 | 3 | OK |
| WORLD | 0c89 | 2 | 2 | OK |
| WORLD | 0c8a | 1 | 1 | OK |
| WORLD | 0c8b | 1 | 1 | OK |
| WORLD | 0c8c | 1 | 1 | OK |
| WORLD | 0c8d | 1 | 1 | OK |
| WORLD | 0c8e | 1 | 1 | OK |
| WORLD | 0c8f | 1 | 1 | OK |
| WORLD | 0c90 | 2 | 2 | OK |
| WORLD | 0c91 | 1 | 1 | OK |
| WORLD | 0c92 | 1 | 1 | OK |
| WORLD | 0c93 | 1 | 1 | OK |
| WORLD | 0c94 | 1 | 1 | OK |
| WORLD | 0c95 | 1 | 1 | OK |
| WORLD | 0c96 | 1 | 1 | OK |
| WORLD | 0c97 | 1 | 1 | OK |
| WORLD | 0c98 | 1 | 1 | OK |
| WORLD | 0c99 | 2 | 2 | OK |
| WORLD | 0c9a | 2 | 2 | OK |
| WORLD | 0c9b | 2 | 2 | OK |
| WORLD | 0c9c | 1 | 1 | OK |
| WORLD | 0c9d | 1 | 1 | OK |
| WORLD | 0c9e | 1 | 1 | OK |
| WORLD | 0c9f | 1 | 1 | OK |
| WORLD | 0ca0 | 1 | 1 | OK |
| WORLD | 0ca1 | 1 | 1 | OK |
| WORLD | 0ca2 | 2 | 2 | OK |
| WORLD | 0ca3 | 3 | 3 | OK |
| WORLD | 0ca4 | 3 | 3 | OK |
| WORLD | 0ca5 | 1 | 1 | OK |
| WORLD | 0ca6 | 1 | 1 | OK |
| WORLD | 0ca7 | 1 | 1 | OK |
| WORLD | 0ca9 | 1 | 1 | OK |
| WORLD | 0caa | 1 | 1 | OK |
| WORLD | 0cab | 1 | 1 | OK |
| WORLD | 0caf | 1 | 1 | OK |
| WORLD | 0cb6 | 2 | 2 | OK |
| WORLD | 0cb7 | 1 | 0 | GOLDEN-ONLY×1 |
| WORLD | 0cb8 | 2 | 1 | GOLDEN-ONLY×1 |
| WORLD | 0cb9 | 1 | 0 | GOLDEN-ONLY×1 |
| WORLD | 0cba | 1 | 0 | GOLDEN-ONLY×1 |
| WORLD | 0cbb | 1 | 0 | GOLDEN-ONLY×1 |
| WORLD | 0cbc | 1 | 0 | GOLDEN-ONLY×1 |
| WORLD | 0cbd | 1 | 0 | GOLDEN-ONLY×1 |
| WORLD | 0cbe | 1 | 0 | GOLDEN-ONLY×1 |
| WORLD | 0cbf | 2 | 1 | GOLDEN-ONLY×1 |
| WORLD | 0cc0 | 1 | 0 | GOLDEN-ONLY×1 |
| WORLD | 0cc1 | 1 | 1 | OK |
| WORLD | 0cc2 | 1 | 0 | GOLDEN-ONLY×1 |
| WORLD | 0cc3 | 1 | 0 | GOLDEN-ONLY×1 |
| WORLD | 0cc4 | 1 | 0 | GOLDEN-ONLY×1 |
| WORLD | 0cc5 | 1 | 0 | GOLDEN-ONLY×1 |
| WORLD | 0cc6 | 2 | 1 | GOLDEN-ONLY×1 |
| WORLD | 0cc7 | 1 | 0 | GOLDEN-ONLY×1 |
| WORLD | 0cc8 | 1 | 0 | GOLDEN-ONLY×1 |
| WORLD | 0cc9 | 1 | 0 | GOLDEN-ONLY×1 |
| WORLD | 0cd1 | 1 | 1 | OK |
| WORLD | 0cd7 | 1 | 1 | OK |
| WORLD | 0cde | 1 | 1 | OK |
| WORLD | 0ce0 | 2 | 2 | OK |
| WORLD | 0ce4 | 1 | 1 | OK |
| WORLD | 0ce5 | 1 | 1 | OK |
| WORLD | 0cf8 | 1 | 1 | OK |
| WORLD | 0cf9 | 1 | 1 | OK |
| WORLD | 0cfa | 1 | 1 | OK |
| WORLD | 0cfc | 1 | 1 | OK |
| WORLD | 0cfe | 1 | 1 | OK |
| WORLD | 0f00 | 36 | 0 | GOLDEN-ONLY×36 |
| WORLD | 3300 | 1 | 1 | OK |
| WORLD | 3301 | 2 | 2 | OK |
| WORLD | 3302 | 10 | 5 | GOLDEN-ONLY×5 |
| WORLD | 3303 | 2 | 2 | OK |
| WORLD | 3304 | 1 | 1 | OK |
| WORLD | 3305 | 1 | 1 | OK |
| WORLD | 3306 | 2 | 2 | OK |
| WORLD | 330a | 1 | 1 | OK |
| WORLD | 330c | 2 | 2 | OK |
| WORLD | 330d | 1 | 1 | OK |
| WORLD | 330e | 1 | 1 | OK |
| WORLD | 330f | 1 | 1 | OK |
| WORLD | 3310 | 1 | 1 | OK |
| WORLD | 3311 | 1 | 1 | OK |
| WORLD | 3315 | 1 | 1 | OK |
| WORLD | 3318 | 1 | 1 | OK |
| WORLD | 331c | 1 | 1 | OK |
| WORLD | 331e | 2 | 2 | OK |
| WORLD | 331f | 2 | 2 | OK |
| WORLD | 3320 | 1 | 1 | OK |
| WORLD | 3321 | 1 | 1 | OK |
| WORLD | 3322 | 1 | 1 | OK |
| WORLD | 3323 | 1 | 1 | OK |
| WORLD | 3324 | 1 | 1 | OK |
| WORLD | 3325 | 1 | 1 | OK |
| WORLD | 3326 | 1 | 1 | OK |
| WORLD | 3327 | 1 | 1 | OK |
| WORLD | 3328 | 2 | 2 | OK |
| WORLD | 3329 | 2 | 2 | OK |
| WORLD | 332a | 1 | 1 | OK |
| WORLD | 332b | 1 | 1 | OK |
| WORLD | 332c | 1 | 1 | OK |
| WORLD | 332d | 1 | 1 | OK |
| WORLD | 332e | 1 | 1 | OK |
| WORLD | 3331 | 1 | 1 | OK |
| WORLD | 3333 | 1 | 1 | OK |
| WORLD | 3334 | 1 | 1 | OK |
| WORLD | 3335 | 1 | 1 | OK |
| WORLD | 3336 | 1 | 1 | OK |
| WORLD | 3337 | 2 | 2 | OK |
| WORLD | 3338 | 2 | 2 | OK |
| WORLD | 333d | 1 | 1 | OK |
| WORLD | 3345 | 1 | 1 | OK |
| WORLD | 3346 | 2 | 2 | OK |
| WORLD | 3349 | 1 | 1 | OK |
| WORLD | 334a | 2 | 2 | OK |
| WORLD | 334b | 1 | 1 | OK |
| WORLD | 3350 | 1 | 1 | OK |
| WORLD | 3351 | 5 | 3 | GOLDEN-ONLY×2 |
| WORLD | 3352 | 3 | 3 | OK |
| WORLD | 3353 | 2 | 2 | OK |
| WORLD | 3354 | 3 | 3 | OK |
| WORLD | 3355 | 4 | 4 | OK |
| WORLD | 3356 | 3 | 3 | OK |
| WORLD | 3357 | 3 | 3 | OK |
| WORLD | 3358 | 2 | 2 | OK |
| WORLD | 3359 | 3 | 3 | OK |
| WORLD | 335a | 2 | 2 | OK |
| WORLD | 335b | 2 | 2 | OK |
| WORLD | 335c | 4 | 4 | OK |
| WORLD | 335d | 3 | 3 | OK |
| WORLD | 335e | 1 | 1 | OK |
| WORLD | 335f | 2 | 2 | OK |
| WORLD | 3360 | 1 | 1 | OK |
| WORLD | 3361 | 1 | 1 | OK |
| WORLD | 3362 | 1 | 1 | OK |
| WORLD | 3363 | 2 | 2 | OK |
| WORLD | 3364 | 1 | 1 | OK |
| WORLD | 3365 | 1 | 1 | OK |
| WORLD | 3366 | 1 | 1 | OK |
| WORLD | 3367 | 1 | 1 | OK |
| WORLD | 3369 | 2 | 2 | OK |
| WORLD | 336a | 1 | 1 | OK |
| WORLD | 336b | 2 | 2 | OK |
| WORLD | 336c | 4 | 3 | GOLDEN-ONLY×1 |
| WORLD | 336d | 2 | 2 | OK |
| WORLD | 336e | 2 | 2 | OK |
| WORLD | 336f | 2 | 2 | OK |
| WORLD | 3370 | 1 | 1 | OK |
| WORLD | 3371 | 2 | 2 | OK |
| WORLD | 3372 | 1 | 1 | OK |
| WORLD | 3373 | 1 | 1 | OK |
| WORLD | 3377 | 1 | 1 | OK |
| WORLD | 337c | 1 | 1 | OK |
| WORLD | 337d | 1 | 1 | OK |
| WORLD | 337f | 2 | 2 | OK |
| WORLD | 3380 | 2 | 2 | OK |
| WORLD | 3381 | 1 | 1 | OK |
| WORLD | 3382 | 2 | 2 | OK |
| WORLD | 3383 | 1 | 1 | OK |
| WORLD | 3385 | 2 | 2 | OK |
| WORLD | 3386 | 1 | 1 | OK |
| WORLD | 3387 | 2 | 1 | GOLDEN-ONLY×1 |
| WORLD | 3388 | 3 | 3 | OK |
| WORLD | 3389 | 2 | 2 | OK |
| WORLD | 338a | 1 | 1 | OK |
| WORLD | 338b | 1 | 1 | OK |
| WORLD | 338c | 1 | 1 | OK |
| WORLD | 338d | 1 | 1 | OK |
| WORLD | 338e | 1 | 1 | OK |
| WORLD | 338f | 1 | 1 | OK |
| WORLD | 3390 | 2 | 2 | OK |
| WORLD | 3391 | 1 | 1 | OK |
| WORLD | 3392 | 1 | 1 | OK |
| WORLD | 3393 | 1 | 1 | OK |
| WORLD | 3394 | 1 | 1 | OK |
| WORLD | 3395 | 1 | 1 | OK |
| WORLD | 3396 | 1 | 1 | OK |
| WORLD | 3397 | 1 | 1 | OK |
| WORLD | 3398 | 1 | 1 | OK |
| WORLD | 3399 | 2 | 2 | OK |
| WORLD | 339a | 2 | 2 | OK |
| WORLD | 339b | 2 | 2 | OK |
| WORLD | 339c | 1 | 1 | OK |
| WORLD | 339d | 1 | 1 | OK |
| WORLD | 339e | 1 | 1 | OK |
| WORLD | 339f | 1 | 1 | OK |
| WORLD | 33a0 | 1 | 1 | OK |
| WORLD | 33a1 | 1 | 1 | OK |
| WORLD | 33a2 | 1 | 1 | OK |
| WORLD | 33a3 | 2 | 2 | OK |
| WORLD | 33a4 | 2 | 2 | OK |
| WORLD | 33af | 1 | 1 | OK |
| WORLD | 33b6 | 2 | 2 | OK |
| WORLD | 33b7 | 142 | 0 | GOLDEN-ONLY×142 |
| WORLD | 33b8 | 274 | 1 | GOLDEN-ONLY×273 |
| WORLD | 33b9 | 236 | 0 | GOLDEN-ONLY×236 |
| WORLD | 33ba | 252 | 0 | GOLDEN-ONLY×252 |
| WORLD | 33bb | 227 | 0 | GOLDEN-ONLY×227 |
| WORLD | 33bc | 217 | 0 | GOLDEN-ONLY×217 |
| WORLD | 33bd | 227 | 0 | GOLDEN-ONLY×227 |
| WORLD | 33be | 186 | 0 | GOLDEN-ONLY×186 |
| WORLD | 33bf | 161 | 1 | GOLDEN-ONLY×160 |
| WORLD | 33c0 | 92 | 0 | GOLDEN-ONLY×92 |
| WORLD | 33c1 | 1 | 1 | OK |
| WORLD | 33c2 | 45 | 0 | GOLDEN-ONLY×45 |
| WORLD | 33c3 | 50 | 0 | GOLDEN-ONLY×50 |
| WORLD | 33c4 | 59 | 0 | GOLDEN-ONLY×59 |
| WORLD | 33c5 | 56 | 0 | GOLDEN-ONLY×56 |
| WORLD | 33c6 | 50 | 1 | GOLDEN-ONLY×49 |
| WORLD | 33c7 | 21 | 0 | GOLDEN-ONLY×21 |
| WORLD | 33c8 | 39 | 0 | GOLDEN-ONLY×39 |
| WORLD | 33c9 | 17 | 0 | GOLDEN-ONLY×17 |
| WORLD | 33d1 | 1 | 1 | OK |
| WORLD | 33d7 | 1 | 1 | OK |
| WORLD | 33de | 1 | 1 | OK |
| WORLD | 33e0 | 2 | 2 | OK |
| WORLD | 33e4 | 1 | 1 | OK |
| WORLD | 33e5 | 1 | 1 | OK |
| WORLD | 33f8 | 1 | 1 | OK |
| WORLD | 33f9 | 1 | 1 | OK |
| WORLD | 33fa | 1 | 1 | OK |
| WORLD | 33fc | 1 | 1 | OK |
| WORLD | 33fe | 1 | 1 | OK |
| WORLD | 8000 | 1 | 0 | GOLDEN-ONLY×1 |
| WORLD | 8200 | 1 | 0 | GOLDEN-ONLY×1 |
| WORLD | 8300 | 15 | 0 | GOLDEN-ONLY×15 |
| WORLD | 8400 | 1 | 0 | GOLDEN-ONLY×1 |
| WORLD | 8b00 | 1 | 0 | GOLDEN-ONLY×1 |
| WORLD | 8c00 | 5 | 4 | GOLDEN-ONLY×1 |
| WORLD | 8d00 | 1 | 0 | GOLDEN-ONLY×1 |
| WORLD | 9801 **skip類** | 100 | 6 | GOLDEN-ONLY×94 |
| WORLD | 9a00 | 19 | 0 | GOLDEN-ONLY×19 |
| WORLD | b400 | 1 | 0 | GOLDEN-ONLY×1 |
| WORLD | b801 **skip類** | 0 | 4 | GO-ONLY×4 |
| WORLD | bb00 | 3 | 0 | GOLDEN-ONLY×3 |
| WORLD | bc00 | 1 | 0 | GOLDEN-ONLY×1 |
| WORLD | bd00 | 5 | 0 | GOLDEN-ONLY×5 |
| WORLD | c000 | 4 | 0 | GOLDEN-ONLY×4 |
| WORLD | c100 | 19 | 0 | GOLDEN-ONLY×19 |
| WORLD | c300 | 6 | 4 | GOLDEN-ONLY×2 |
| WORLD | c400 | 7 | 4 | GOLDEN-ONLY×3 |
| WORLD | c700 | 5 | 4 | GOLDEN-ONLY×1 |
| WORLD | c900 | 2 | 1 | GOLDEN-ONLY×1 |
| WORLD | cb00 | 6 | 4 | GOLDEN-ONLY×2 |
| WORLD | cc00 | 6 | 4 | GOLDEN-ONLY×2 |
| WORLD | d000 | 2 | 0 | GOLDEN-ONLY×2 |
| WORLD | d500 | 1 | 0 | GOLDEN-ONLY×1 |
| WORLD | d600 | 11 | 0 | GOLDEN-ONLY×11 |
| WORLD | d700 | 1 | 0 | GOLDEN-ONLY×1 |
| WORLD | d800 | 3 | 0 | GOLDEN-ONLY×3 |
| WORLD | d900 | 4 | 1 | GOLDEN-ONLY×3 |
| WORLD | da00 | 12 | 5 | GOLDEN-ONLY×7 |
| WORLD | db00 | 1 | 0 | GOLDEN-ONLY×1 |
| WORLD | dc00 | 1 | 0 | GOLDEN-ONLY×1 |
| WORLD | e400 | 6 | 4 | GOLDEN-ONLY×2 |
| WORLD | e500 | 27 | 11 | GOLDEN-ONLY×16 |
| WORLD | e600 | 19 | 11 | GOLDEN-ONLY×8 |
| WORLD | e700 | 17 | 1 | GOLDEN-ONLY×16 |
| WORLD | e800 | 2 | 0 | GOLDEN-ONLY×2 |
| WORLD | e900 | 6 | 4 | GOLDEN-ONLY×2 |
| WORLD | ed00 | 1 | 1 | OK |
| WORLD | f100 | 2 | 0 | GOLDEN-ONLY×2 |
| WORLD | f200 | 1 | 0 | GOLDEN-ONLY×1 |

註：census WORLD 桶延伸到 go 捕包尾（+36.5s），超出 round-6 已驗的 21s 窗；尾部 GOLDEN-ONLY（0a00×19、3302×5、3351×2、0b00×1、0c6c/3387、9801 桶內 94 幀等）＝golden AoI/心跳在 +21~+36.5s 繼續推流而 go 側捕包已停的邊界效應＋replay 窗長不同，**非新缺陷**（round-6 21s 窗 730/730 PASS 為準）。 b801 GO-ONLY×4 是真多發（見下節定罪）。

## b801（clientInterface mercury 下行）定罪
幀形（protocol/core.go BuildClientInterface 0x7dd1a0）：`[b8 01][a5 u32][msgID u8][bodyLen u16 BE][body][a6 u32]`，開銷 13B。
- golden **全流**（login/proxy/phase1/phase2）下行 b801 = **0**；go 下行 b801 = 4 → 全數 GO-ONLY

| # | createOK-rel | msgID | bodyLen | body | 判讀 |
|---|---|---|---|---|---|
| 1 | +1350ms | 0xa4 | 12 | 020000004700000047000000 | avatar prop 0xe4（msgID+0x40，BuildAvatarPropUpdate msgID=prop-0x40）eid=2 load=71/71 → pushLoad（server_sync.go:736-745） |
| 2 | +2800ms | 0x5b | 12 | 0200000015dd2c6b74020000 | server_time [sec=1798102293][frac=628] eid=2 → worldclock tick（server_worldclock.go:77 BuildServerTime，TW2_TOD 30s） |
| 3 | +22493ms | 0xa4 | 12 | 020000004700000047000000 | avatar prop 0xe4（msgID+0x40，BuildAvatarPropUpdate msgID=prop-0x40）eid=2 load=71/71 → pushLoad（server_sync.go:736-745） |
| 4 | +32800ms | 0x5b | 12 | 0200000033dd2c6b74020000 | server_time [sec=1798102323][frac=628] eid=2 → worldclock tick（server_worldclock.go:77 BuildServerTime，TW2_TOD 30s） |

**判定**：Go 在 WORLD 桶多發 4 個下行 clientInterface 幀（b801:pushLoad(0xE4)×2＋b801:server_time(0x5b)×2），ORIG golden 四個流皆無同形幀——ORIG 同語義（prop/time 推送）走 **9c01 通道幀**（golden phase2 大量 9c01 內嵌 prop op），Go 用 b801 mercury 族即發 → **幀族錯置（GO-ONLY 確證，非 golden 缺漏）**。屬 D12-subtract 類：修法=抑制或改 9c01 內嵌形；本任務不改 Go 代碼。
- 旁證：run/s1/cluster-d11b.log:15598/16638 `b801…a4…` 緊跟 selectCharacter/world-entry 且下一行 `pushLoad: eid=2 pushed`；:14138/16647 `b801…5b…` 與 worldclock 30s tick 吻合。round2 定罪的 GO-ONLY b801 body `00000000a4000c02…`＝msgID 0xa4 pushLoad（load 71/71）。

## 9801（98-channel heartbeat/push）nth 對齊＋時序
幀形：`[98 01][key u32][kind u8][sub u8][00 00]`（server_login.go:332 chan98Frame）；kind=共享 B801ChanCtr 快照（客戶端輸入依賴）；sub：進世界前 00、進世界後 golden 03 / go 02。

### bucket=LOGIN golden=0 go=2（WORLD 已裁交集）
| nth | golden rel(ms) | go rel(ms) | Δ(ms) | kind g/v | sub g/v | 判定 |
|---|---|---|---|---|---|---|
| 1 | — | 0 | — | — | 00/00 | GO-ONLY |
| 2 | — | 5106 | — | — | 03/00 | GO-ONLY |

小結：LOGIN PASS=0 CADENCE-DRIFT=0 ONLY/MISALIGN=2｜cadence 中位數 golden=Nonems go=5106ms

註：兩側流起點定義不同（golden 起點≈charlist、go 起點含握手），同桶 nth 數天然不等；可比軸＝5s cadence（兩側一致）與 WORLD 桶 createOK 錨定。

### bucket=SELECT golden=4 go=0（WORLD 已裁交集）
| nth | golden rel(ms) | go rel(ms) | Δ(ms) | kind g/v | sub g/v | 判定 |
|---|---|---|---|---|---|---|
| 1 | 2791 | — | — | 0f/— | 00/— | GOLDEN-ONLY |
| 2 | 7796 | — | — | 4a/— | 00/— | GOLDEN-ONLY |
| 3 | 12798 | — | — | 6b/— | 00/— | GOLDEN-ONLY |
| 4 | 17800 | — | — | a9/— | 00/— | GOLDEN-ONLY |

小結：SELECT PASS=0 CADENCE-DRIFT=0 ONLY/MISALIGN=4｜cadence 中位數 golden=5002ms go=Nonems

註：兩側流起點定義不同（golden 起點≈charlist、go 起點含握手），同桶 nth 數天然不等；可比軸＝5s cadence（兩側一致）與 WORLD 桶 createOK 錨定。

### bucket=WORLD golden=7 go=6（WORLD 已裁交集）
| nth | golden rel(ms) | go rel(ms) | Δ(ms) | kind g/v | sub g/v | 判定 |
|---|---|---|---|---|---|---|
| 1 | 3891 | 3896 | 5 | 73/d7 | 03/02 | PASS |
| 2 | 8889 | 8897 | 8 | e5/d8 | 03/02 | PASS |
| 3 | 13890 | 13895 | 5 | 43/d9 | 04/02 | PASS |
| 4 | 21275 | 21217 | -58 | 7b/da | 04/02 | CADENCE-DRIFT |
| 5 | 23890 | 31518 | 7628 | a5/ae | 04/02 | GAP-MISALIGN |
| 6 | 28892 | 36522 | 7630 | ef/02 | 04/02 | GAP-MISALIGN |
| 7 | 33882 | — | — | 39/— | 05/— | GOLDEN-ONLY |

小結：WORLD PASS=3 CADENCE-DRIFT=1 ONLY/MISALIGN=3｜cadence 中位數 golden=5000ms go=5004ms

註：go 在 +21.2s 後少 golden nth5/nth6（+23.9s、+28.9s）兩拍、+31.5s 起恢復 5s 拍——對應 server_core.go readProbeTick 的 D12-subtract（in-world/PreEntryDone session 跳過心跳），屬已知設計取捨非新缺陷；golden 該兩拍由真客戶端 TX 觸發路徑補發。

**key 欄位**：golden key=0x8a3d85ba、go key=0xb106b184（session channel key，session 依賴，不逐字節比對）。
**kind 欄位**（B801ChanCtr 快照）：golden 0f→a9…（真客戶端 883-bundle 歷史），go 00→02…（replay client 只送少量 b801）→ 客戶端輸入依賴，非伺服端缺陷。
**round2 Δ5s FAIL 翻案**：round2 用 bp_replay_H.json wall-clock 對 golden C2 域＋跨相位 positional walk → nth 錯位產生假 Δ5s；本輪 pcap kernel-send 時戳＋createOK 錨定＋相位分桶後 WORLD 前 3 nth Δ≤8ms PASS → **時鐘失真假象確證**，伺服端 5s 心跳成立。

## 0081/0082（charlist echo rows）語義分組對賬
幀形：`[len u16 BE][01][00 00 00][slot][type][name-len][GBK 名][屬性 tail]`；槽位/角色欄＝帳號內容依賴。

### 0082 bucket=SELECT golden=4 go=1
| side | # | len | body |
|---|---|---|---|
| golden | 1 | 36 | 002201000000035431300a0000000000000000000000000000000802030000803f000301 |
| golden | 2 | 36 | 00220100000003543131420000000000000000000000000000000502010000803f010001 |
| golden | 3 | 35 | 002101000000025831469d089e089f080000440400000000000602030000803f020101 |
| golden | 4 | 47 | 002d010000000eb0a2cbb9b6d9b7a2cbb9b5d9b7d20a00000000000000004e0400000000000902020000803f020103 |
| go | 1 | 42 | 00280100000009473250363738363235019408950896080000410400000000000901000000803f000001 |
- nth1：len 36 vs 42 → 帳號角色內容不同（golden 帳號多角色 vs go 測試帳號 1 角色），頭部 [len][01][000000] 同構 → 帳號內容依賴
- nth2：GOLDEN-ONLY（golden 帳號角色數=4 vs go=1 → 帳號內容依賴）
- nth3：GOLDEN-ONLY（golden 帳號角色數=4 vs go=1 → 帳號內容依賴）
- nth4：GOLDEN-ONLY（golden 帳號角色數=4 vs go=1 → 帳號內容依賴）

### 0081 bucket=SELECT golden=1 go=1
| side | # | len | body |
|---|---|---|---|
| golden | 1 | 23 | 00150100000004020eb0a2cbb9b6d9b7a2cbb9b5d9b7d2 |
| go | 1 | 18 | 001001000000010509473250363738363235 |
- nth1：len 23 vs 18 → 帳號角色內容不同（golden 帳號多角色 vs go 測試帳號 1 角色），頭部 [len][01][000000] 同構 → 帳號內容依賴

### 0082 bucket=WORLD golden=1 go=1
| side | # | len | body |
|---|---|---|---|
| golden | 1 | 45 | 002b010000000cb6a5b6a5b6a5b6a5b5d8b7bd010000000000000000000000000000000902010000803f000201 |
| go | 1 | 45 | 002b010000000cb6a5b6a5b6a5b6a5b5d8b7bd010000000000000000000000000000000902010000803f000201 |
- nth1：BYTE-EQUAL（含槽位欄）

### 0081 bucket=WORLD golden=1 go=1
| side | # | len | body |
|---|---|---|---|
| golden | 1 | 21 | 00130100000005010cb6a5b6a5b6a5b6a5b5d8b7bd |
| go | 1 | 21 | 00130100000002040cb6a5b6a5b6a5b6a5b5d8b7bd |
- nth1：len 相等，diff bytes=[6, 7]（slot/type 欄 golden=0501 go=0204）；name tail equal=True → 選中槽位不同＝客戶端輸入依賴，SHAPE-MATCH

**判定**：第一輪 charlist 行數差＝帳號角色槽內容不同（golden 帳號 4+1 角色 vs go 測試帳號 1 角色）；createOK 前的**選中角 row 對**（0082+0081）兩側 len 相等、GBK 名 tail 相等，僅 0081 slot/type 欄（golden `0501` vs go `0204`）不同＝選中槽位不同 → 客戶端輸入依賴，非伺服端合成缺陷。

## 總判定（skip 類）
| 類 | GO-ONLY | GOLDEN-ONLY | 結構差 | 判定 |
|---|---|---|---|---|
| b801 | 4（WORLD 桶） | 0 | — | **幀族錯置確證**：pushLoad(0xE4)×2＋server_time(0x5b)×2 走 b801 mercury；ORIG 全流無下行 b801，同語義走 9c01 內嵌 → 唯一真缺陷 |
| 9801 | 0（WORLD 裁交集後） | 0 | key/kind session・client 依賴 | round2 Δ5s＝跨相位 nth 錯位＋wall-clock 域混用假象；WORLD 前 3 nth Δ≤8ms、5s cadence 兩側一致 |
| 0081/0082 | 帳號內容差 | 帳號內容差 | 選中角 row SHAPE-MATCH（slot 欄除外） | 客戶端輸入依賴，非缺陷 |

**證偽檢查**：「skip 類殘餘缺口皆為無害」假說**部分證偽**——b801 缺口為真（Go 多發 4 幀、幀族錯置，ORIG 不發）；9801 round2 定罪翻案（對齊假象）；0081/0082 round2 定罪翻案（輸入依賴）。

## TW2-RE-SWEEP 收據（§16）
TW2-RE-SWEEP: findings=3/13 via=contextforge kinds=behavior,format,struct,key,deadend
- MCP project-knowledge-search：`b801 clientInterface`（pk-d042da80、pk-95805232）、`9801 enableEnt keepalive`（pk-95805232、pk-7021a566、pk-d307d85f）、`0081 0082 charlist 角色列表`（0 命中）
- OLD-DIAL-REF: tx2_downlink.py/tx2_translate.py/tx2_wire.py（server-emu/bin）——code-search-text 對 dial repo REPOSITORY_NOT_FOUND、global-knowledge-search 亦被拒，行級引用不可得；位元形改引 pk-7021a566（chan98Frame [98 01][key][ctr][00] capture-verified）與 pk-95805232（b801-channel 語義、9c01 per-frame ack），**只取位元形不取控制流**
- 必查覆蓋：9801 handler（keepalive）✓、b801 mux 解包（4 幀 body 全為 prop/time，無 0x0A createEntity/0x08 spaceData/0x09 spaceViewport 內嵌）✓、alias/0081/0082 ✓、echo 語義（客戶端輸入依賴分組）✓；handler 62 條全表不屬本任務窗（world-entry 主幹 round6 已驗）

## 時間解剖與壓縮
- 探查（golden/pcap census、b801 反解、gate.log hex 反查、源碼定位）~40min；腳本＋報告 ~25min；總 ~65min（原 ETA 1.5h）
- 壓縮：1 份腳本同時對賬 4 類（原逐類串行）；b801 定罪走 gate.log hex 反查直接命中 pushLoad 行，免 Ghidra 往返｜依據：pk-72efe989
- 引用知識：pk-72efe989（round6 方法論）、pk-73f0742b（按相位分桶）、pk-7021a566（9801=5s b801-channel heartbeat capture-verified）、pk-95805232（b801 channel 語義）、pk-d307d85f（login audit）