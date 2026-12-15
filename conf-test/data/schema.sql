-- ============================================================
-- 天下贰 1.0.106 最小服务端 · 数据库 schema（自动生成，勿手改）
-- 生成器：tools/defs2schema.js
-- 输入  ：data/defs/_defs_parsed.json（由 tools/wdf_defs.js 从 res/entities.wdf 抽取）
-- 表结构规则依据 BigWorld 2.0.1 dbmgr_mysql 源码，见生成器头注释
-- ============================================================

PRAGMA foreign_keys = ON;

-- Academe   (clientIndex=0, Implements=[iBuilding], 属性 1 条, 持久化 1 条)
CREATE TABLE IF NOT EXISTS "tbl_Academe" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT,
  "ratio" INTEGER DEFAULT 100
);

-- Armory   (clientIndex=1, Implements=[iBuilding], 属性 1 条, 持久化 1 条)
CREATE TABLE IF NOT EXISTS "tbl_Armory" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT,
  "products" BLOB DEFAULT '[]'
);

-- Account   (clientIndex=2, Implements=[], 属性 9 条, 持久化 5 条)
CREATE TABLE IF NOT EXISTS "tbl_Account" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT,
  "playerName" TEXT,
  "password" TEXT,
  "characters" BLOB,
  "valid" INTEGER DEFAULT 1,
  "guide" INTEGER DEFAULT 1
);

-- ArrestStub   (clientIndex=3, Implements=[iBaseNoCell,iGlobal], 属性 5 条, 持久化 1 条)
CREATE TABLE IF NOT EXISTS "tbl_ArrestStub" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT,
  "playerName" TEXT
);

-- AttendTent   (clientIndex=4, Implements=[iTent], 属性 1 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_AttendTent" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Avatar   (clientIndex=5, Implements=[iProxyWithCell,iCell,iCombatUnit], 属性 146 条, 持久化 76 条)
CREATE TABLE IF NOT EXISTS "tbl_Avatar" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT,
  "userGroup" INTEGER DEFAULT 0,
  "petName" TEXT,
  "petOption" INTEGER DEFAULT 0,
  "aspect" BLOB,
  "physique" BLOB,
  "cash" INTEGER DEFAULT 0,
  "spaceNo" INTEGER,
  "stone" BLOB,
  "equipment" BLOB,
  "inv" BLOB,
  "booth" BLOB,
  "mart" BLOB,
  "tradeMark" INTEGER DEFAULT 0,
  "clan" BLOB,
  "foe" BLOB,
  "quarryRole" TEXT,
  "isAlive" INTEGER DEFAULT 1,
  "attrib" BLOB,
  "hp" INTEGER,
  "sp" INTEGER,
  "pp" INTEGER,
  "exp" INTEGER DEFAULT 0,
  "attrib_point" INTEGER DEFAULT 0,
  "pk_flag" INTEGER,
  "pk_crazy_cooldown" INTEGER,
  "pk_flag_time" INTEGER,
  "pk_prison_time" INTEGER,
  "monster_souls" BLOB,
  "real_skills" BLOB,
  "sskills" BLOB,
  "sspoint" INTEGER DEFAULT 0,
  "quests" BLOB DEFAULT '[]',
  "questFlag" BLOB DEFAULT '[]',
  "questData" BLOB DEFAULT '{}',
  "schoolQuestFlag" INTEGER DEFAULT 0,
  "schoolQuest" INTEGER DEFAULT 0,
  "randomSchoolQuest" INTEGER DEFAULT 0,
  "schoolQuestTurn" INTEGER DEFAULT 0,
  "schoolQuestDouble" INTEGER DEFAULT 32,
  "lastDoubleTime" INTEGER DEFAULT 0,
  "nextSchoolQuestTime" INTEGER DEFAULT 0,
  "schoolQuestData" BLOB DEFAULT '{}',
  "bigRingQuest" INTEGER DEFAULT 0,
  "bigRQTurn" INTEGER DEFAULT 0,
  "bigRingQuestTime" INTEGER DEFAULT 0,
  "bigRQTimes" BLOB DEFAULT '{}',
  "ringQuestHistory" BLOB DEFAULT '[]',
  "ringQuestTurn" INTEGER DEFAULT 0,
  "ringQuestFlag" INTEGER DEFAULT 0,
  "ringQuest" INTEGER DEFAULT 0,
  "randomRingQuest" INTEGER DEFAULT 0,
  "ringQuestData" BLOB DEFAULT '{}',
  "ringQuestDouble" INTEGER DEFAULT 20,
  "ringQDAvailable" INTEGER DEFAULT 5,
  "nextRingQuestTime" INTEGER DEFAULT 0,
  "teamRQTotalBonus" INTEGER DEFAULT 0,
  "teamMonsterMark" INTEGER DEFAULT 0,
  "teamRQMember" BLOB DEFAULT '[]',
  "skillMemory" BLOB DEFAULT '[]',
  "wsCoolDown" BLOB DEFAULT '{}',
  "henshin" INTEGER DEFAULT 0,
  "itemCoolDown" BLOB DEFAULT '{}',
  "playerName" TEXT,
  "accountDBID" INTEGER,
  "accountRole" TEXT,
  "shortcut" TEXT,
  "atlas" INTEGER DEFAULT 5,
  "atlas2" INTEGER DEFAULT 6,
  "online" BLOB,
  "friends" BLOB,
  "barrel" BLOB,
  "cask" BLOB,
  "petExtra" BLOB,
  "petCustom" TEXT,
  "bidRecord" BLOB,
  "formulas" BLOB DEFAULT '[]'
);

-- Bank   (clientIndex=6, Implements=[iBuilding], 属性 1 条, 持久化 1 条)
CREATE TABLE IF NOT EXISTS "tbl_Bank" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT,
  "ratio" INTEGER DEFAULT 100
);

-- Barrack   (clientIndex=7, Implements=[iBuilding], 属性 2 条, 持久化 2 条)
CREATE TABLE IF NOT EXISTS "tbl_Barrack" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT,
  "cntGuard" INTEGER DEFAULT 0,
  "dayGuard" INTEGER DEFAULT 0
);

-- BizStub   (clientIndex=8, Implements=[iBaseNoCell,iGlobal], 属性 1 条, 持久化 1 条)
CREATE TABLE IF NOT EXISTS "tbl_BizStub" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT,
  "playerName" TEXT
);

-- BuildingPoint   (clientIndex=9, Implements=[iBaseWithCell,iCell,iGround], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_BuildingPoint" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- City   (clientIndex=10, Implements=[iBaseNoCell], 属性 16 条, 持久化 12 条)
CREATE TABLE IF NOT EXISTS "tbl_City" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT,
  "playerName" TEXT,
  "cityNo" INTEGER,
  "cityStamp" INTEGER DEFAULT '0L',
  "hpRate" REAL DEFAULT 1,
  "costRate" REAL DEFAULT 1,
  "delayRate" REAL DEFAULT 1,
  "maxGrade" INTEGER DEFAULT 1,
  "grounds" BLOB,
  "clanName" TEXT,
  "clanDBID" INTEGER DEFAULT '0L',
  "preClanName" TEXT,
  "preClanDBID" INTEGER DEFAULT '0L'
);

-- CityEngine   (clientIndex=11, Implements=[iCityEngine], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_CityEngine" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- CityEngine2   (clientIndex=12, Implements=[iCityEngine], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_CityEngine2" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- CityEngine3   (clientIndex=13, Implements=[iCityEngine], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_CityEngine3" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- CityEngine4   (clientIndex=14, Implements=[iCityEngine], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_CityEngine4" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- CityEngine5   (clientIndex=15, Implements=[iCityEngine], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_CityEngine5" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- CityEngine6   (clientIndex=16, Implements=[iCityEngine], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_CityEngine6" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- CityEngine7   (clientIndex=17, Implements=[iCityEngine], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_CityEngine7" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- CityEngine8   (clientIndex=18, Implements=[iCityEngine], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_CityEngine8" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- CityFlag   (clientIndex=19, Implements=[iBaseWithCell,iCell], 属性 5 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_CityFlag" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- CityGate   (clientIndex=20, Implements=[iBuilding], 属性 8 条, 持久化 1 条)
CREATE TABLE IF NOT EXISTS "tbl_CityGate" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT,
  "gateStatus" INTEGER DEFAULT 2
);

-- CityGuard   (clientIndex=21, Implements=[iBaseWithCell,iCell,iAICombatUnit], 属性 14 条, 持久化 12 条)
CREATE TABLE IF NOT EXISTS "tbl_CityGuard" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT,
  "playerName" TEXT,
  "spaceNo" INTEGER,
  "roleName" TEXT,
  "petName" TEXT,
  "cityNo" INTEGER DEFAULT 0,
  "clanName" TEXT,
  "clanDBID" INTEGER DEFAULT '0L',
  "guardSort" INTEGER,
  "guardLevel" INTEGER,
  "roadID" INTEGER,
  "liveTime" INTEGER,
  "deductTime" INTEGER
);

-- Clan   (clientIndex=22, Implements=[iBaseNoCell], 属性 32 条, 持久化 25 条)
CREATE TABLE IF NOT EXISTS "tbl_Clan" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT,
  "playerName" TEXT,
  "tenet" TEXT,
  "bulletin" TEXT,
  "dossier" BLOB,
  "logo" BLOB,
  "stamp" INTEGER,
  "fisc" INTEGER DEFAULT 0,
  "fisk" BLOB,
  "limit" INTEGER DEFAULT 0,
  "scale" INTEGER DEFAULT 0,
  "execution" INTEGER DEFAULT 0,
  "armament" INTEGER DEFAULT 0,
  "cStatus" INTEGER DEFAULT 0,
  "dayCheck" INTEGER,
  "crisesOfMember" INTEGER DEFAULT 0,
  "crisesOfFisc" INTEGER DEFAULT 0,
  "crisesOfActive" INTEGER DEFAULT 0,
  "crisesOfKing" INTEGER DEFAULT 0,
  "crisesOfDisband" INTEGER DEFAULT 0,
  "atDisband" INTEGER DEFAULT 'False',
  "immortal" INTEGER DEFAULT 'False',
  "kingName" TEXT,
  "members" BLOB,
  "citys" BLOB,
  "techs" BLOB
);

-- ClanStub   (clientIndex=23, Implements=[iBaseNoCell,iGlobal], 属性 9 条, 持久化 6 条)
CREATE TABLE IF NOT EXISTS "tbl_ClanStub" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT,
  "playerName" TEXT,
  "founders" BLOB,
  "sponsors" BLOB,
  "rels" BLOB,
  "warfares" BLOB,
  "battles" BLOB
);

-- Dak   (clientIndex=24, Implements=[iCell,iBaseWithCell], 属性 8 条, 持久化 8 条)
CREATE TABLE IF NOT EXISTS "tbl_Dak" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT,
  "playerName" TEXT,
  "spaceNo" INTEGER,
  "typeNo" INTEGER,
  "estabTime" INTEGER,
  "roleName" TEXT,
  "petName" TEXT,
  "records" BLOB,
  "inClose" INTEGER DEFAULT 0
);

-- DepotHouse   (clientIndex=25, Implements=[iBuilding], 属性 1 条, 持久化 1 条)
CREATE TABLE IF NOT EXISTS "tbl_DepotHouse" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT,
  "depot" BLOB
);

-- DefyTent   (clientIndex=26, Implements=[iTent], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_DefyTent" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- EttendTent   (clientIndex=27, Implements=[iBaseWithCell,iCell], 属性 8 条, 持久化 8 条)
CREATE TABLE IF NOT EXISTS "tbl_EttendTent" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT,
  "playerName" TEXT,
  "spaceNo" INTEGER,
  "roleName" TEXT,
  "petName" TEXT,
  "cityNo" INTEGER DEFAULT 0,
  "holderName" TEXT,
  "holderDBID" INTEGER,
  "alreadyEttend" INTEGER DEFAULT 'False'
);

-- Hall   (clientIndex=28, Implements=[iBuilding], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Hall" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- House   (clientIndex=29, Implements=[iBuilding], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_House" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- InlayShop   (clientIndex=30, Implements=[iBuilding], 属性 1 条, 持久化 1 条)
CREATE TABLE IF NOT EXISTS "tbl_InlayShop" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT,
  "ratio" INTEGER DEFAULT 100
);

-- MsgStub   (clientIndex=31, Implements=[iBaseNoCell,iGlobal], 属性 4 条, 持久化 2 条)
CREATE TABLE IF NOT EXISTS "tbl_MsgStub" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT,
  "playerName" TEXT,
  "notes" BLOB
);

-- RankStub   (clientIndex=32, Implements=[iBaseNoCell,iGlobal], 属性 3 条, 持久化 3 条)
CREATE TABLE IF NOT EXISTS "tbl_RankStub" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT,
  "playerName" TEXT,
  "score" BLOB DEFAULT '{}',
  "speed" BLOB DEFAULT '{}'
);

-- Shoppe   (clientIndex=33, Implements=[iBuilding], 属性 4 条, 持久化 4 条)
CREATE TABLE IF NOT EXISTS "tbl_Shoppe" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT,
  "products" BLOB DEFAULT '[]',
  "ratio" INTEGER DEFAULT 100,
  "store" BLOB,
  "stock" BLOB
);

-- SkillSchool   (clientIndex=34, Implements=[iBuilding], 属性 1 条, 持久化 1 条)
CREATE TABLE IF NOT EXISTS "tbl_SkillSchool" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT,
  "extra" BLOB DEFAULT '{}'
);

-- Temple   (clientIndex=35, Implements=[iBuilding], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Temple" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- AcademeMan   (clientIndex=36, Implements=[], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_AcademeMan" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- AcademeMng   (clientIndex=37, Implements=[], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_AcademeMng" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- ArmoryMan   (clientIndex=38, Implements=[], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_ArmoryMan" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- ArmoryMng   (clientIndex=39, Implements=[], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_ArmoryMng" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Alchemist   (clientIndex=40, Implements=[iBaseWithCell,iCell,iPlaceble], 属性 6 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Alchemist" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- ArrestBoard   (clientIndex=41, Implements=[iPlaceble,iBaseWithCell,iCell], 属性 3 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_ArrestBoard" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- AttendTentMan   (clientIndex=42, Implements=[], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_AttendTentMan" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Bait   (clientIndex=43, Implements=[iCell], 属性 2 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Bait" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- BankMan   (clientIndex=44, Implements=[], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_BankMan" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- BankMng   (clientIndex=45, Implements=[], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_BankMng" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- BarrackMan   (clientIndex=46, Implements=[], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_BarrackMan" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- BarrackMng   (clientIndex=47, Implements=[], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_BarrackMng" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- BaseStub   (clientIndex=48, Implements=[iBaseNoCell,iGlobal], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_BaseStub" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Begetter   (clientIndex=49, Implements=[iBaseNoCell], 属性 3 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Begetter" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Bird   (clientIndex=50, Implements=[], 属性 9 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Bird" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Boatyard   (clientIndex=51, Implements=[iCell,iBaseWithCell,iPlaceble], 属性 4 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Boatyard" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Boss   (clientIndex=52, Implements=[], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Boss" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- BossManager   (clientIndex=53, Implements=[iBaseWithCell,iCell], 属性 4 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_BossManager" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- BoutPole   (clientIndex=54, Implements=[iCell], 属性 3 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_BoutPole" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Captor   (clientIndex=55, Implements=[iBaseWithCell,iCell,iAICombatUnit], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Captor" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- CityPortal   (clientIndex=56, Implements=[iBaseWithCell,iCell], 属性 4 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_CityPortal" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- CitySentinel   (clientIndex=57, Implements=[iBaseWithCell,iCell,iAICombatUnit], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_CitySentinel" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- CitySoldier   (clientIndex=58, Implements=[iBaseWithCell,iCell,iAICombatUnit], 属性 5 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_CitySoldier" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- CityStub   (clientIndex=59, Implements=[iBaseNoCell,iGlobal], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_CityStub" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- CityWarrior   (clientIndex=60, Implements=[], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_CityWarrior" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- CityWarrior2   (clientIndex=61, Implements=[], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_CityWarrior2" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- CityWarrior3   (clientIndex=62, Implements=[], 属性 3 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_CityWarrior3" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- CityWarrior4   (clientIndex=63, Implements=[], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_CityWarrior4" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- CityWarrior5   (clientIndex=64, Implements=[], 属性 2 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_CityWarrior5" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- CityWarrior6   (clientIndex=65, Implements=[], 属性 3 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_CityWarrior6" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- CityWarrior7   (clientIndex=66, Implements=[], 属性 3 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_CityWarrior7" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- CityWarrior8   (clientIndex=67, Implements=[], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_CityWarrior8" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Channel   (clientIndex=68, Implements=[iBaseNoCell], 属性 1 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Channel" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Clairvoyant   (clientIndex=69, Implements=[iCell,iBaseWithCell,iPlaceble], 属性 3 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Clairvoyant" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- ClanATM   (clientIndex=70, Implements=[iCell,iBaseWithCell], 属性 3 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_ClanATM" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- ClanCreator   (clientIndex=71, Implements=[iBaseWithCell,iCell,iPlaceble], 属性 3 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_ClanCreator" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- ClanSatrap   (clientIndex=72, Implements=[iBaseWithCell,iCell,iPlaceble], 属性 3 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_ClanSatrap" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Custos   (clientIndex=73, Implements=[iBaseWithCell,iCell,iPlaceble], 属性 4 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Custos" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Dawdler   (clientIndex=74, Implements=[iCell,iBaseWithCell], 属性 25 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Dawdler" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- DepotMan   (clientIndex=75, Implements=[], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_DepotMan" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- DepotMng   (clientIndex=76, Implements=[], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_DepotMng" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Demiurge   (clientIndex=77, Implements=[iCell,iBaseWithCell], 属性 7 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Demiurge" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- DefyTentMan   (clientIndex=78, Implements=[], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_DefyTentMan" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Doraemon   (clientIndex=79, Implements=[iCell,iBaseWithCell], 属性 2 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Doraemon" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- EquMakingNpc   (clientIndex=80, Implements=[iCell], 属性 4 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_EquMakingNpc" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- ExitPoint   (clientIndex=81, Implements=[iCell], 属性 3 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_ExitPoint" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Fish   (clientIndex=82, Implements=[], 属性 9 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Fish" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Flock   (clientIndex=83, Implements=[iCell], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Flock" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- GateMng   (clientIndex=84, Implements=[], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_GateMng" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- GateWatcher   (clientIndex=85, Implements=[iBaseWithCell,iCell,iAICombatUnit], 属性 6 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_GateWatcher" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- GemMakingNpc   (clientIndex=86, Implements=[iCell], 属性 4 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_GemMakingNpc" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- HallMan   (clientIndex=87, Implements=[], 属性 5 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_HallMan" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- HallMng   (clientIndex=88, Implements=[], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_HallMng" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Host   (clientIndex=89, Implements=[], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Host" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- HouseMan   (clientIndex=90, Implements=[], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_HouseMan" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- HouseMng   (clientIndex=91, Implements=[], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_HouseMng" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- InlayMan   (clientIndex=92, Implements=[], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_InlayMan" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- InlayMng   (clientIndex=93, Implements=[], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_InlayMng" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- ItemExchanger   (clientIndex=94, Implements=[iBaseWithCell,iCell,iPlaceble], 属性 8 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_ItemExchanger" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- ItemStub   (clientIndex=95, Implements=[iBaseNoCell,iGlobal], 属性 5 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_ItemStub" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Jailer   (clientIndex=96, Implements=[iBaseWithCell,iCell,iAICombatUnit], 属性 4 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Jailer" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Jailor   (clientIndex=97, Implements=[iCell,iAICombatUnit], 属性 4 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Jailor" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- KillPoint   (clientIndex=98, Implements=[iCell,iBaseWithCell], 属性 9 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_KillPoint" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Kobold   (clientIndex=99, Implements=[], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Kobold" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Lightning   (clientIndex=100, Implements=[], 属性 4 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Lightning" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- MachineTool   (clientIndex=101, Implements=[iBaseWithCell,iCell,iPlaceble], 属性 4 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_MachineTool" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- MagicField   (clientIndex=102, Implements=[iCell], 属性 5 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_MagicField" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Mammon   (clientIndex=103, Implements=[], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Mammon" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Mentor   (clientIndex=104, Implements=[iCell,iBaseWithCell,iPlaceble], 属性 5 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Mentor" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- MinePoint   (clientIndex=105, Implements=[], 属性 7 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_MinePoint" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- MineStub   (clientIndex=106, Implements=[iBaseNoCell,iGlobal], 属性 6 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_MineStub" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Monster   (clientIndex=107, Implements=[iCell,iAICombatUnit], 属性 30 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Monster" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- MngStub   (clientIndex=108, Implements=[iBaseNoCell,iGlobal], 属性 5 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_MngStub" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- PlaceHolder   (clientIndex=109, Implements=[iCell,iBaseWithCell], 属性 3 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_PlaceHolder" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- PlayerPackage   (clientIndex=110, Implements=[iCell], 属性 11 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_PlayerPackage" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Probe   (clientIndex=111, Implements=[iCell], 属性 8 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Probe" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Puppet   (clientIndex=112, Implements=[], 属性 4 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Puppet" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- QIExchanger   (clientIndex=113, Implements=[iBaseWithCell,iCell,iPlaceble], 属性 8 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_QIExchanger" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- QMCreator   (clientIndex=114, Implements=[iBaseWithCell,iPlaceble,iCell], 属性 10 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_QMCreator" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- QuestBox   (clientIndex=115, Implements=[iPlaceble], 属性 4 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_QuestBox" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- QuestNpc   (clientIndex=116, Implements=[iBaseWithCell,iCell,iPlaceble], 属性 9 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_QuestNpc" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- QuestObject   (clientIndex=117, Implements=[iBaseWithCell,iCell,iPlaceble], 属性 6 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_QuestObject" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- QueueStub   (clientIndex=118, Implements=[iBaseNoCell,iGlobal], 属性 4 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_QueueStub" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Relic   (clientIndex=119, Implements=[iCell], 属性 2 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Relic" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- RelivePoint   (clientIndex=120, Implements=[iCell,iBaseWithCell,iPlaceble], 属性 2 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_RelivePoint" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- ReliveWare   (clientIndex=121, Implements=[iCell,iBaseWithCell,iPlaceble], 属性 3 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_ReliveWare" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- RingQuestBox   (clientIndex=122, Implements=[iPlaceble], 属性 4 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_RingQuestBox" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- RingQuestNpc   (clientIndex=123, Implements=[iBaseWithCell,iCell,iPlaceble], 属性 9 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_RingQuestNpc" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- RoadSign   (clientIndex=124, Implements=[], 属性 1 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_RoadSign" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- RollStub   (clientIndex=125, Implements=[iBaseNoCell,iGlobal], 属性 2 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_RollStub" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- RQMUNpc   (clientIndex=126, Implements=[iBaseWithCell,iCell,iPlaceble], 属性 14 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_RQMUNpc" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- SchoolQuestBox   (clientIndex=127, Implements=[iPlaceble], 属性 1 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_SchoolQuestBox" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- SchoolQuestNpc   (clientIndex=128, Implements=[iBaseWithCell,iCell,iPlaceble], 属性 8 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_SchoolQuestNpc" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- SecondSkillMaster   (clientIndex=129, Implements=[iBaseWithCell,iCell,iPlaceble], 属性 5 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_SecondSkillMaster" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- ShoppeMan   (clientIndex=130, Implements=[], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_ShoppeMan" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- ShoppeMng   (clientIndex=131, Implements=[], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_ShoppeMng" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- SkillMan   (clientIndex=132, Implements=[], 属性 1 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_SkillMan" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- SkillMaster   (clientIndex=133, Implements=[iBaseWithCell,iCell,iPlaceble], 属性 9 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_SkillMaster" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- SkillMng   (clientIndex=134, Implements=[], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_SkillMng" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Space   (clientIndex=135, Implements=[iBase,iCell], 属性 9 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Space" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- SpaceMarker   (clientIndex=136, Implements=[iBase,iCell], 属性 2 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_SpaceMarker" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- SpanPoint   (clientIndex=137, Implements=[iCell,iBaseWithCell,iPlaceble], 属性 14 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_SpanPoint" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- SpanTrap   (clientIndex=138, Implements=[iCell,iBaseWithCell,iPlaceble], 属性 11 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_SpanTrap" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- SpanWare   (clientIndex=139, Implements=[iCell,iBaseWithCell,iPlaceble], 属性 5 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_SpanWare" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- SpawnBoss   (clientIndex=140, Implements=[iCell,iBaseWithCell,iPlaceble], 属性 16 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_SpawnBoss" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- SpawnPoint   (clientIndex=141, Implements=[iBaseWithCell,iCell,iPlaceble], 属性 27 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_SpawnPoint" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- SQMonsterCreator   (clientIndex=142, Implements=[iCell], 属性 6 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_SQMonsterCreator" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Stone   (clientIndex=143, Implements=[iCell,iBaseWithCell,iPlaceble], 属性 9 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Stone" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- SummonedBeast   (clientIndex=144, Implements=[iCell,iAICombatUnit], 属性 5 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_SummonedBeast" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- SwiftHorse   (clientIndex=145, Implements=[iCell,iBaseWithCell,iPlaceble], 属性 3 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_SwiftHorse" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- SystemTrader   (clientIndex=146, Implements=[iCell,iBaseWithCell,iPlaceble], 属性 6 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_SystemTrader" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- TempleMan   (clientIndex=147, Implements=[], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_TempleMan" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- TempleMng   (clientIndex=148, Implements=[], 属性 0 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_TempleMng" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Thunder   (clientIndex=149, Implements=[iCell], 属性 1 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Thunder" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Tinker   (clientIndex=150, Implements=[iCell,iBaseWithCell], 属性 10 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Tinker" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Trap   (clientIndex=151, Implements=[iCell], 属性 7 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Trap" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- Turnkey   (clientIndex=152, Implements=[iCell,iBaseWithCell], 属性 5 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_Turnkey" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- WeatherSystem   (clientIndex=153, Implements=[iCell], 属性 7 条, 持久化 0 条)
CREATE TABLE IF NOT EXISTS "tbl_WeatherSystem" (
  "id" INTEGER PRIMARY KEY AUTOINCREMENT
);

-- 便捷索引：凡有 roleName/playerName 列的实体，建唯一索引便于按名查
CREATE UNIQUE INDEX IF NOT EXISTS "idx_tbl_Account_playerName" ON "tbl_Account"("playerName");
CREATE UNIQUE INDEX IF NOT EXISTS "idx_tbl_ArrestStub_playerName" ON "tbl_ArrestStub"("playerName");
CREATE UNIQUE INDEX IF NOT EXISTS "idx_tbl_Avatar_playerName" ON "tbl_Avatar"("playerName");
CREATE UNIQUE INDEX IF NOT EXISTS "idx_tbl_BizStub_playerName" ON "tbl_BizStub"("playerName");
CREATE UNIQUE INDEX IF NOT EXISTS "idx_tbl_City_playerName" ON "tbl_City"("playerName");
CREATE UNIQUE INDEX IF NOT EXISTS "idx_tbl_CityGuard_playerName" ON "tbl_CityGuard"("playerName");
CREATE UNIQUE INDEX IF NOT EXISTS "idx_tbl_Clan_playerName" ON "tbl_Clan"("playerName");
CREATE UNIQUE INDEX IF NOT EXISTS "idx_tbl_ClanStub_playerName" ON "tbl_ClanStub"("playerName");
CREATE UNIQUE INDEX IF NOT EXISTS "idx_tbl_Dak_playerName" ON "tbl_Dak"("playerName");
CREATE UNIQUE INDEX IF NOT EXISTS "idx_tbl_EttendTent_playerName" ON "tbl_EttendTent"("playerName");
CREATE UNIQUE INDEX IF NOT EXISTS "idx_tbl_MsgStub_playerName" ON "tbl_MsgStub"("playerName");
CREATE UNIQUE INDEX IF NOT EXISTS "idx_tbl_RankStub_playerName" ON "tbl_RankStub"("playerName");
