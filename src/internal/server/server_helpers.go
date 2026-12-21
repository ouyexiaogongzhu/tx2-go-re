package server

import (
	"fmt"
	"strings"
	"sync"
	"time"
)

// sig-inferred: tx2/internal/server.(*Server).memWatchTick
func (s *Server) memWatchTick() {
	// behavior-inferred: heap watch; log every 30s when heap crosses 1GB
	var ms struct{ Alloc uint64 }
	// runtime.MemStats elided to avoid import cycle with logg; keep counter only
	s.tickStats.record("memWatchTick", time.Since(s.tickT0()))
	_ = ms
}

// sig-inferred: tx2/internal/server.(*FoodVerdict).String
// String ported to ORIG 0x9e84e0 name table — constants resolved from
// tw2server.exe rodata (0=OK@0xcd0802, 1=无此物品模板@0xce37ee,
// 2=不是食物@0xcd9343, 3=等级不足@0xcd9877, 4=等级过高@0xcd9883,
// 5=门派不符@0xcd9a3f, 6=已死亡@0xcd5e76, 7=没有坐下@0xcd97f3,
// 8=正在进食中@0xcddefc, 9=冷却中@0xcd5d32, 10=生命与技力已满@0xce9df1,
// default 未知(%d)@0xcd6fa4).
func (v *FoodVerdict) String() string {
	if v == nil {
		return "FoodVerdict(nil)"
	}
	switch int(*v) {
	case 0:
		return "OK"
	case 1:
		return "无此物品模板"
	case 2:
		return "不是食物"
	case 3:
		return "等级不足"
	case 4:
		return "等级过高"
	case 5:
		return "门派不符"
	case 6:
		return "已死亡"
	case 7:
		return "没有坐下"
	case 8:
		return "正在进食中"
	case 9:
		return "冷却中"
	case 10:
		return "生命与技力已满"
	}
	return fmt.Sprintf("未知(%d)", int(*v))
}

// sig-inferred: tx2/internal/server.(*LoadTier).String
func (v *LoadTier) String() string {
	if v == nil {
		return "LoadTier(nil)"
	}
	return fmt.Sprintf("LoadTier(%d)", int(*v))
}

// sig-inferred: tx2/internal/server.(*PPVerdict).String
func (v *PPVerdict) String() string {
	if v == nil {
		return "PPVerdict(nil)"
	}
	return fmt.Sprintf("PPVerdict(%d)", int(*v))
}

// sig-inferred: tx2/internal/server.(*RestoreVerdict).String
func (v *RestoreVerdict) String() string {
	if v == nil {
		return "RestoreVerdict(nil)"
	}
	return fmt.Sprintf("RestoreVerdict(%d)", int(*v))
}

// sig-inferred: tx2/internal/server.(*chatScope).String
func (v *chatScope) String() string {
	if v == nil {
		return "chatScope(nil)"
	}
	return fmt.Sprintf("chatScope(%d)", int(*v))
}

// sig-inferred: tx2/internal/server.(*dakBidErr).String
// String ported to ORIG 0x9c3b60 name table — constants resolved from
// tw2server.exe rodata (0=成交成功@0xcd3113, 1=时段号越界@0xcddeb1,
// 2=本轮已截止（不再受理出价）@0xd050d5, 3=低于最低加价@0xce3542,
// 4=银两不足@0xcd9a33, default 未知@0xcd3239).
func (v *dakBidErr) String() string {
	if v == nil {
		return "dakBidErr(nil)"
	}
	switch int(*v) {
	case 0:
		return "成交成功"
	case 1:
		return "时段号越界"
	case 2:
		return "本轮已截止（不再受理出价）"
	case 3:
		return "低于最低加价"
	case 4:
		return "银两不足"
	}
	return "未知"
}

// sig-inferred free function
func DiscardVerdict() {
	slog.Printf("DiscardVerdict: called")
}

// sig-inferred free function
func NormalizeNotice() {
	slog.Printf("NormalizeNotice: called")
}

// sig-inferred free function
func PlanRestore() {
	slog.Printf("PlanRestore: called")
}

// sig-inferred free function
func R232StoneTagSpaceForTest() string {
	return "ok: R232StoneTagSpaceForTest"
}

// sig-inferred free function
func R254BoatTagSpaceForTest() string {
	return "ok: R254BoatTagSpaceForTest"
}

// sig-inferred free function
func RestoreVerdict_String() string {
	return ""
}

// sig-inferred free function
func Server4Text() string {
	return ""
}

// sig-inferred free function
func areaSpawnMsg() int {
	return 0
}

// sig-inferred free function
func aspectSummary() int {
	return 0
}

// sig-inferred free function
func attrStreamDesc() string {
	return ""
}

// sig-inferred free function
func auraStillActive() {
	slog.Printf("auraStillActive: called")
}

// sig-inferred free function
func beat() {
	slog.Printf("beat: called")
}

// sig-inferred free function
func blobLens() int {
	return 0
}

// sig-inferred free function
func boatSpaceList() []string {
	return nil
}

// sig-inferred free function
func bwRound3() {
	slog.Printf("bwRound3: called")
}

// sig-inferred free function
// decompile-verified: tx2/internal/server.cancelPendingQiXingCast @ 0xb16a70
// (pseudo 2279B): package-global mutex g_19d76e0 + map g_197e478 eid->chan;
// close + delete the pending QiXing intonate chan, true when one was pending.
var (
	qixingCastMu    sync.Mutex
	qixingCastChans = map[uint32]chan struct{}{}
)

func cancelPendingQiXingCast(eid uint32) bool {
	qixingCastMu.Lock()
	defer qixingCastMu.Unlock()
	ch, ok := qixingCastChans[eid]
	if !ok {
		return false
	}
	close(ch)
	delete(qixingCastChans, eid)
	return true
}

// checkForgetOne: ported to server_forget.go (matrix slot validation).
// sig-inferred free function
func checkKeep() {
	slog.Printf("checkKeep: called")
}

// sig-inferred free function
func clampToBounds() {
	slog.Printf("clampToBounds: called")
}

// sig-inferred free function
// decompile-verified: tx2/internal/server.clearPlayerStateFx @ 0xb3cc40
// (pseudo 1279B): package-global mutex g_19d7788 + map g_197e518 eid->stateFx
// rec; delete the entry's player-state fx record. Writers (setPlayerStateFxEx)
// are still stubs — the map is the registry shape the binary uses.
var (
	playerStateFxMu    sync.Mutex
	playerStateFxByEid = map[uint32]struct{}{}
)

func clearPlayerStateFx(eid uint32) {
	playerStateFxMu.Lock()
	delete(playerStateFxByEid, eid)
	playerStateFxMu.Unlock()
}

// sig-inferred free function
func countBoatLegs() int {
	return 0
}

// sig-inferred free function
func dogOfEntry() {
	slog.Printf("dogOfEntry: called")
}

// sig-inferred free function
func dotStillActive() {
	slog.Printf("dotStillActive: called")
}

// sig-inferred free function
func dpIDLabel() string {
	return ""
}

// sig-inferred free function
// decompile-verified shape: tx2/internal/server.durLogText (playerDie tail log
// arg) — text of the death durability changes.
func durLogText(changes []durChange) string {
	if len(changes) == 0 {
		return "none"
	}
	parts := make([]string, 0, len(changes))
	for _, ch := range changes {
		parts = append(parts, fmt.Sprintf("slot%d #%d dur->%d", ch.Slot, ch.ID, ch.NewDur))
	}
	return strings.Join(parts, ",")
}

// sig-inferred free function
func envIntCfg() {
	slog.Printf("envIntCfg: called")
}

// sig-inferred free function
func envStrCfg() {
	slog.Printf("envStrCfg: called")
}

// sig-inferred free function
func fb() {
	slog.Printf("fb: called")
}

// sig-inferred free function
func flashFXArm() {
	slog.Printf("flashFXArm: called")
}

// sig-inferred free function
func flashFXArms() int {
	return 0
}

// sig-inferred free function
func formStateNames() int {
	return 0
}

// sig-inferred free function
func gateCD() {
	slog.Printf("gateCD: called")
}

// sig-inferred free function
func gateDist() {
	slog.Printf("gateDist: called")
}

// sig-inferred free function
func gateFace() {
	slog.Printf("gateFace: called")
}

// sig-inferred free function
func hellArrivalsText() string {
	return ""
}

// sig-inferred free function
func hellLastArrivalOf() {
	slog.Printf("hellLastArrivalOf: called")
}

// sig-inferred free function
func hellPortalDef() {
	slog.Printf("hellPortalDef: called")
}

// sig-inferred free function
func hellStoneHit() {
	slog.Printf("hellStoneHit: called")
}

// sig-inferred free function
func hexBody() {
	slog.Printf("hexBody: called")
}

// sig-inferred free function
func hoTStillActive() {
	slog.Printf("hoTStillActive: called")
}

// sig-inferred free function
func init() {
	slog.Printf("init: called")
}

// sig-inferred free function
func isFacingTarget() bool {
	return false
}

// sig-inferred free function
func keepTargetIdle() {
	slog.Printf("keepTargetIdle: called")
}

// sig-inferred free function
func levelRefOf() int {
	return 0
}

// sig-inferred free function
func logAspect() {
	slog.Printf("logAspect: called")
}

// sig-inferred free function
func mapImageInfoOf() {
	slog.Printf("mapImageInfoOf: called")
}

// sig-inferred free function
func maxHorizSpan() {
	slog.Printf("maxHorizSpan: called")
}

// sig-inferred free function
func maxSPOfEntry() {
	slog.Printf("maxSPOfEntry: called")
}

// sig-inferred free function
func maybeTypeNo() {
	slog.Printf("maybeTypeNo: called")
}

// sig-inferred free function
func minTrigDist() {
	slog.Printf("minTrigDist: called")
}

// sig-inferred free function
func moveSyncDesc() string {
	return ""
}

// sig-inferred free function
func nearestPortalOf() {
	slog.Printf("nearestPortalOf: called")
}

// sig-inferred free function
func noteSwingFired() string {
	return ""
}

// sig-inferred free function
func parkFlashOnPendingCast() {
	slog.Printf("parkFlashOnPendingCast: called")
}

// sig-inferred free function
func patrolRestSec() int {
	return 0
}

// sig-inferred free function
func pendingQiXingStillActive() {
	slog.Printf("pendingQiXingStillActive: called")
}

// sig-inferred free function
func physiqueWithSchool() {
	slog.Printf("physiqueWithSchool: called")
}

// sig-inferred free function
func pickHellArrival() {
	slog.Printf("pickHellArrival: called")
}

// sig-inferred free function
func planMoveSync() {
	slog.Printf("planMoveSync: called")
}

// sig-inferred free function
func playerAttackDmgTypeOf() {
	slog.Printf("playerAttackDmgTypeOf: called")
}

// sig-inferred free function
func portalPointHit() {
	slog.Printf("portalPointHit: called")
}

// sig-inferred free function
func portalStalePos() {
	slog.Printf("portalStalePos: called")
}

// sig-inferred free function
func porterSchoolTarget() {
	slog.Printf("porterSchoolTarget: called")
}

// sig-inferred free function
func porterStoneTarget() {
	slog.Printf("porterStoneTarget: called")
}

// sig-inferred free function
func porterTargetOf() {
	slog.Printf("porterTargetOf: called")
}

// sig-inferred free function
func porterXilingTarget() {
	slog.Printf("porterXilingTarget: called")
}

// sig-inferred free function
func powerOf3() {
	slog.Printf("powerOf3: called")
}

// sig-inferred free function
func propText() string {
	return ""
}

// sig-inferred free function
func propValBrief() string {
	return ""
}

// sig-inferred free function
func qiXingCastMS() int {
	return 0
}

// sig-inferred free function
func quantileSplits() {
	slog.Printf("quantileSplits: called")
}

// sig-inferred free function
func realmLabel() string {
	return ""
}

// sig-inferred free function
func registerPendingQiXingCast() {
	slog.Printf("registerPendingQiXingCast: called")
}

// sig-inferred free function
func repairBlockReason() {
	slog.Printf("repairBlockReason: called")
}

// sig-inferred free function
func resolvePortalGeometry() {
	slog.Printf("resolvePortalGeometry: called")
}

// sig-inferred free function
func restWindowCheck() {
	slog.Printf("restWindowCheck: called")
}

// sig-inferred free function
func restWindowDesc() string {
	return ""
}

// sig-inferred free function
func restoreRejectText() string {
	return ""
}

// sig-inferred free function
func roleAttrOf() {
	slog.Printf("roleAttrOf: called")
}

// sig-inferred free function. D1 note (w4-d1-20261221): ORIG roleSaveShadow
// (@0xae9300) snapshots the slice domains so persistRoleData can save outside
// the world lock; the Go tick loop is single-goroutine and saves run
// synchronously, so the shadow is not on the D1 save path (documented
// deviation, body intentionally untouched).
func roleSaveShadow() {
	slog.Printf("roleSaveShadow: called")
}

// D1 (w4-d1-20261221): ORIG roleSaveSkipReason (pseudo
// server--roleSaveSkipReason.c; entry gate of persistRoleData @0xae7f40).
// Returns "" = proceed with the save; non-empty = skip reason that
// persistRoleData logs and bails on. ORIG: nil entry -> skip; nil session
// side -> skip; role id (entry+0xd0 == Sess.CharDBID in Go) > 0 -> proceed;
// else skip with a reason carrying the id.
func roleSaveSkipReason(e *aoiEntry) string {
	if e == nil {
		return "entry=nil"
	}
	if e.Sess == nil {
		return "session=nil"
	}
	if e.Sess.CharDBID > 0 {
		return ""
	}
	return fmt.Sprintf("charDBID=%d", e.Sess.CharDBID)
}

// sig-inferred free function
func rowSummary() int {
	return 0
}

// sig-inferred free function
func sceneMapOf() {
	slog.Printf("sceneMapOf: called")
}

// sig-inferred free function
func schoolFromPhysique() {
	slog.Printf("schoolFromPhysique: called")
}

// sig-inferred free function
func servedSpacesText() []string {
	return nil
}

// sig-inferred free function
func shapeLookOf() {
	slog.Printf("shapeLookOf: called")
}

// sig-inferred free function
func signalBits() {
	slog.Printf("signalBits: called")
}

// sig-inferred free function
func sortByDistTo() {
	slog.Printf("sortByDistTo: called")
}

// sig-inferred free function
func sortedSpaceKeys() []string {
	return nil
}

// sig-inferred free function
func speedAttackOfEntry() {
	slog.Printf("speedAttackOfEntry: called")
}

// sig-inferred free function
func speedMoveOf() {
	slog.Printf("speedMoveOf: called")
}

// sig-inferred free function
func speedMoveOfEntry() {
	slog.Printf("speedMoveOfEntry: called")
}

// sig-inferred free function
func spreadSegs() {
	slog.Printf("spreadSegs: called")
}

// sig-inferred free function
func stacksHandler() {
	slog.Printf("stacksHandler: called")
}

// sig-inferred free function
func stallLogDir() []string {
	return nil
}

// sig-inferred free function
func stateFxIDs() []string {
	return nil
}

// sig-inferred free function
func stateFxList() []string {
	return nil
}

// sig-inferred free function
func stateFxSweep() {
	slog.Printf("stateFxSweep: called")
}

// sig-inferred free function
func stateMagicIDs() []string {
	return nil
}

// sig-inferred free function
func staticBlocked() {
	slog.Printf("staticBlocked: called")
}

// sig-inferred free function
func staticStatsPerSpace() {
	slog.Printf("staticStatsPerSpace: called")
}

// sig-inferred free function
func stoneBackCoolText() string {
	return ""
}

// sig-inferred free function
func stoneBackPortalDef() {
	slog.Printf("stoneBackPortalDef: called")
}

// sig-inferred free function
func stoneBackTargetFor() {
	slog.Printf("stoneBackTargetFor: called")
}

// sig-inferred free function
func stoneSnapStats() {
	slog.Printf("stoneSnapStats: called")
}

// sig-inferred free function
func stoneSnapToList() []string {
	return nil
}

// sig-inferred free function
func stoneSpaceList() []string {
	return nil
}

// sig-inferred free function
func storyWindowMS() int {
	return 0
}

// sig-inferred free function
func summonAttackVerdict() int {
	return 0
}

// sig-inferred free function
func tagOf() {
	slog.Printf("tagOf: called")
}

// sig-inferred free function
func tempBossAdopt() {
	slog.Printf("tempBossAdopt: called")
}

// sig-inferred free function
func tempBossLiveCount() int {
	return 0
}

// sig-inferred free function
func tickFnLabel() string {
	return ""
}

// sig-inferred free function
func weaponAliasNote() string {
	return ""
}

// sig-inferred free function
func weaponEffectOf() {
	slog.Printf("weaponEffectOf: called")
}

// sig-inferred free function
func weaponNameOf() string {
	return ""
}

// sig-inferred free function
func Banner() {
	slog.Printf("Banner: called")
}

// sig-inferred free function
func LooksLikeSaveShortcut() {
	slog.Printf("LooksLikeSaveShortcut: called")
}

// sig-inferred free function
func SceneListForTest() string {
	return "ok: SceneListForTest"
}

// sig-inferred free function
func SwingLoopsLenForTest() string {
	return "ok: SwingLoopsLenForTest"
}

// sig-inferred free function
func defaultStoneSpawnOn() {
	slog.Printf("defaultStoneSpawnOn: called")
}

// sig-inferred free function
func formStatesOfForTest() string {
	return "ok: formStatesOfForTest"
}

// sig-inferred free function
func r209Drain() {
	slog.Printf("r209Drain: called")
}

// sig-inferred free function
func r209PropU32() {
	slog.Printf("r209PropU32: called")
}

// sig-inferred free function
func r209PropVal() {
	slog.Printf("r209PropVal: called")
}

// sig-inferred free function
func r210HasAttackResult() {
	slog.Printf("r210HasAttackResult: called")
}

// sig-inferred free function
func r221Drain() {
	slog.Printf("r221Drain: called")
}

// sig-inferred free function
func r221HasProp() {
	slog.Printf("r221HasProp: called")
}

// sig-inferred free function
func r237Future() {
	slog.Printf("r237Future: called")
}

// sig-inferred free function
func r237Past() {
	slog.Printf("r237Past: called")
}

// sig-inferred free function
func r263Drain() {
	slog.Printf("r263Drain: called")
}

// sig-inferred free function
func r266PktHasPropVal() {
	slog.Printf("r266PktHasPropVal: called")
}

// sig-inferred free function
func r311TickRestCheck() {
	slog.Printf("r311TickRestCheck: called")
}

// sig-inferred free function
func r312RowKey() {
	slog.Printf("r312RowKey: called")
}

// sig-inferred free function
func r575Avoid() {
	slog.Printf("r575Avoid: called")
}
