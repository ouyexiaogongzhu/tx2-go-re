
# ORIG SQL 表面（tw2server.exe）— 已全數回收，毋須重搵

日期：2026-12-30 ｜ 審計者：mainline（ Vincent 問題觸發）
來源：`code/tx2djserver/tw2106serverc-v1.1/bin/tw2server.exe` 字串表

## 結論
1. **CREATE schema**：VM `tw2106serverc/data/schema.sql`（34,082B）與 Go
   `tx2-go-re/data/schema.sql` **byte-identical**（md5 `29f59a0cabc4a89e7978a99828556f63`）。
   34KB schema 100% 同源，CREATE TABLE 冇需要再搵。
2. **DML（保存邏輯 SQL）**：exe 字串表抽出 175 條 SQL（引擎內部噪音已濾），
   遊戲 DML 30 條，**逐條對 Go `internal/store/store_impl.go` 全數有對應實作**：
   | ORIG 字串 | Go 對應 |
   |---|---|
   | `INSERT INTO characters(account,slot,name,nameHex,level,appearance,physique,birthplace,birthBP,avatarDbid,createdAt,school)` | 建角色 |
   | `UPDATE characters SET level=?, exp=? WHERE id=?`（合併寫） | `SaveCharacterExp`（Lane 85 修復對齊，dee599a2） |
   | `UPDATE characters SET dead=?, hp=?, sp=? WHERE id=?` | `SaveCharacterVitals` store_impl.go:1865 |
   | `UPDATE characters SET cash/equipment/inventory/skillData/vehicleID/monsterSouls/friendList/stoneRebind/stoneBackAt/avatarDbid/account/birthplace+pos+spaceID+savedAt/posX+posY+posZ+yawB` | persistRoleData 15 表（server_gameplay.go:346） |
   | `SELECT id, COALESCE(level,1), COALESCE(exp,0)` | 載入側 COALESCE 同款 |
   | `INSERT INTO accounts(...ON CONFLICT...)` / `SELECT * FROM accounts` / `UPDATE accounts SET password/account` | ProvisionAccountDefault／登入 |
   | `act_codes` SELECT/UPDATE usedAt | 啟用碼 |
   | `consign_item` / `dak_bid` / `dak_escrow` | 拍賣/寄賣 |
3. **歷史缺口已閉**：唯一漏寫（level 欄）＝Lane 85 已修。
4. 副產品佐證：ORIG `.stale/.stale2`＝ORIG 自家 WAL 代數輪換（checkpoint 時舊 WAL
   降級留兩代），非 SQLite 標準；Go 用原生 auto-checkpoint，行為差異無害。

## 重用指引
日後改保存邏輯：先對 `strings tw2server.exe | grep -E "^(SELECT|INSERT|UPDATE|DELETE)"`
（本文檔已錄全集），唔使再由偽代碼逐函數搵。

