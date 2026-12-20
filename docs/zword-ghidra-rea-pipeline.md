# ORIG 逆向知識補編管道（zword + Ghidra + REA）— 2026-12-20 定案

## 何時用
任何「Go 實現有、但 ORIG decompile 依據缺」嘅盲區（例：login→charlist 零角色區，tw2gate.exe 當年冇掃）。

## 管道（每個盲區照行，唔使再研究工具）
1. **zword 先查**（~/bin/zword，底層＝Ghidra）：查 extract/decompiled/ corpus（3707 函數）有冇現成件 — 最平，先做
2. **缺源 → Ghidra 定點補編**：照 S4 模式（zword CLI ＋ extract/decompiled/supplement/ 命名 server--<func>.c），更新 SUPPLEMENT-INDEX.md；禁全量重分析（v4.2 拍板）
3. **定位/交叉引用 → REA**（runner-rea，Nomad 235 desktop）：G2 清單嘅批量盲區先用 REA 試一件（佢強項係喺周邊 exe 定位「邊個函數對應邊個協議行為」）；順就成批轉，唔順退 zword CLI，同類失敗兩次換類（禁第三次）
4. **實捕驗證收尾**：補完用 ORIG 實捕（183 VM harness＋tcpdump 32200/32201）或幀對照驗證 → verified；冇實捕 → unverified 標記，等 Wave 4 對拍命中先升級

## 分級（G2 覆蓋率審計 2026-12-20）
- Tier 1＝login→charlist→create→world 必經：即刻補
- Tier 2＝入世界後高頻（chat/move/AoI）：即刻補
- Tier 3＝功能面（mail/friend/quest/GM）：出 spec 標 unverified，命中先驗
- PARKED（dak/shop/boat）：唔動

## 訓記（為何有呢條管道）
zword parity 0.9965 只量度有實捕嘅區——tw2gate/tw2chat/tw2game/tw2dbmgr 等周邊 exe 淺掃（11/7/6/5 件 vs server 1044）令 login 區成盲區，M0 卡 C0000005 先爆。zyword 語料主 server 區扎实，唔使重做。

## 實證錨點
- M0 取證：pk-0f5d8b3f；G13 charlist 先例：pk-0a51c41a；S4 補體模式：extract/decompiled/supplement/ 18 件
- 老 dial 對照（只取位元形）：~/c9/dial2/tx2_wire.py:318 build_charlist_msgs_ex
- 相關報告：docs/superpowers/reports/2026-12-20-zword-coverage-audit.md（G2）、2026-12-20-login-charlist-orig-truth.md（G1）
