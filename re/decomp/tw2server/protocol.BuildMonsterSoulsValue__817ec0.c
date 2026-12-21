
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1  [24] func_817ec0(undefined8 *param_1,int param_2)

{
  undefined8 uVar1;
  uint extraout_RCX;
  sdword *psVar5;
  undefined1 auVar2 [24];
  undefined1 auVar3 [24];
  uint extraout_RCX_00;
  undefined1 auVar4 [24];
  int iVar6;
  uint uVar7;
  uint uVar8;
  int unaff_R14;
  undefined1 auVar9 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  uint uStack_138;
  int iStack_130;
  undefined4 *puStack_128;
  undefined8 *puStack_120;
  undefined8 uStack_118;
  undefined8 *puStack_110;
  undefined8 *puStack_108;
  undefined4 *puStack_100;
  undefined *puStack_f8;
  undefined8 *puStack_f0;
  int iStack_e8;
  int iStack_e0;
  undefined8 uStack_d8;
  undefined8 uStack_70;
  
  puStack0000000000000008 = param_1;
  iStack0000000000000010 = param_2;
  while (&uStack_138 <= *(uint **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  auVar2._0_8_ = (undefined4 *)func_0x0044af40(&UNK_00c42ea0,4);
  psVar5 = _tx2_internal_config_SoulWireValue;
  iVar6 = _DAT_0197f7c8;
  if (_DAT_0197f7c8 < 5) {
    if (_DAT_0197f7c8 == 3) {
      if (((short)*_tx2_internal_config_SoulWireValue == 0x6172) &&
         (*(char *)((int)_tx2_internal_config_SoulWireValue + 2) == 'w')) goto LAB_00817f90;
    }
    else if ((_DAT_0197f7c8 == 4) && (*_tx2_internal_config_SoulWireValue == 0x656e6f6e))
    goto LAB_00817f90;
  }
  else if (_DAT_0197f7c8 == 6) {
    if ((*_tx2_internal_config_SoulWireValue == 0x6b636970) &&
       ((short)_tx2_internal_config_SoulWireValue[1] == 0x656c)) goto LAB_00817f90;
  }
  else if ((((_DAT_0197f7c8 == 7) && (*_tx2_internal_config_SoulWireValue == 0x6b636970)) &&
           ((short)_tx2_internal_config_SoulWireValue[1] == 0x656c)) &&
          (*(char *)((int)_tx2_internal_config_SoulWireValue + 6) == '1')) goto LAB_00817f90;
  psVar5 = (sdword *)&UNK_00cd1e0a;
  iVar6 = 5;
LAB_00817f90:
  if ((iStack0000000000000010 == 0) ||
     (((iVar6 == 5 && (*psVar5 == 0x74706d65)) && ((char)psVar5[1] == 'y')))) {
    auVar2._8_8_ = 4;
    auVar2._16_8_ = 4;
    return auVar2;
  }
  if (((iVar6 == 7) && (*psVar5 == 0x6b636970)) &&
     (((short)psVar5[1] == 0x656c && (*(char *)((int)psVar5 + 6) == '1')))) {
    puStack_100 = auVar2._0_8_;
    puStack_108 = (undefined8 *)
                  func_0x0044ade0(&UNK_00caf220,iStack0000000000000010,iStack0000000000000010,
                                  puStack0000000000000008);
    uVar1 = func_0x0040ac20(puStack_108,iStack0000000000000010,iStack0000000000000010);
    puStack_f8 = &tx2_internal_protocol_BuildMonsterSoulsValue_func1;
    puStack_f0 = puStack_108;
    iStack_e8 = iStack0000000000000010;
    iStack_e0 = iStack0000000000000010;
    func_0x00493060(&UNK_00c3f140,uVar1,&puStack_f8);
    *puStack_100 = (sdword)iStack0000000000000010;
    iStack_130 = 0;
    uVar7 = 4;
    puStack_128 = puStack_100;
    puStack_110 = puStack_108;
    uVar8 = 4;
    while( true ) {
      uStack_d8 = *puStack_110;
      func_0x0046598c();
      func_0x0046598c();
      auVar9 = func_0x008176a0();
      uStack_138 = uVar8 + auVar9._8_8_;
      if (uVar7 < uStack_138) {
        uStack_118 = auVar9._0_8_;
        puStack_128 = (undefined4 *)func_0x0044b020(&UNK_00c42ea0,puStack_128);
        uVar1 = uStack_118;
        uVar7 = extraout_RCX;
      }
      else {
        uVar1 = auVar9._0_8_;
      }
      func_0x00465cc0(uVar8 + (int)puStack_128,uVar1,auVar9._8_8_);
      iStack_130 = iStack_130 + 1;
      if (iStack0000000000000010 <= iStack_130) break;
      puStack_110 = puStack_110 + 0xd;
      uVar8 = uStack_138;
    }
    auVar3._8_8_ = uStack_138;
    auVar3._0_8_ = puStack_128;
    auVar3._16_8_ = uVar7;
    return auVar3;
  }
  *auVar2._0_8_ = (sdword)iStack0000000000000010;
  iStack_130 = 0;
  uVar7 = 4;
  puStack_120 = puStack0000000000000008;
  uVar8 = 4;
  while( true ) {
    uStack_70 = *puStack_120;
    puStack_128 = auVar2._0_8_;
    func_0x0046598c();
    func_0x0046598c();
    auVar9 = func_0x008176a0();
    uStack_138 = uVar8 + auVar9._8_8_;
    if (uVar7 < uStack_138) {
      uStack_118 = auVar9._0_8_;
      puStack_128 = (undefined4 *)func_0x0044b020(&UNK_00c42ea0,puStack_128);
      uVar1 = uStack_118;
      uVar7 = extraout_RCX_00;
    }
    else {
      uVar1 = auVar9._0_8_;
    }
    func_0x00465cc0(uVar8 + (int)puStack_128,uVar1,auVar9._8_8_);
    iStack_130 = iStack_130 + 1;
    if (iStack0000000000000010 <= iStack_130) break;
    puStack_120 = puStack_120 + 0xd;
    auVar2._0_8_ = puStack_128;
    uVar8 = uStack_138;
  }
  auVar4._8_8_ = uStack_138;
  auVar4._0_8_ = puStack_128;
  auVar4._16_8_ = uVar7;
  return auVar4;
}

