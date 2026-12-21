
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_b008e0(undefined8 *param_1,int param_2,int param_3,byte param_4)

{
  uint uVar1;
  undefined8 extraout_RAX;
  undefined8 extraout_RAX_00;
  undefined8 extraout_RAX_01;
  undefined8 extraout_RCX;
  undefined8 uVar2;
  undefined8 extraout_RCX_00;
  undefined8 extraout_RCX_01;
  undefined8 extraout_RBX;
  undefined8 extraout_RBX_00;
  undefined8 extraout_RBX_01;
  int iVar3;
  undefined8 extraout_R11;
  int unaff_R14;
  double dVar4;
  undefined1 auVar5 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  int iStack0000000000000018;
  byte bStack0000000000000020;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined8 uStack_78;
  undefined8 uStack_70;
  undefined8 uStack_68;
  undefined8 uStack_60;
  undefined *puStack_58;
  undefined8 uStack_50;
  undefined *puStack_48;
  undefined8 uStack_40;
  undefined *puStack_38;
  undefined *puStack_30;
  undefined *puStack_28;
  undefined *puStack_20;
  undefined *puStack_18;
  undefined8 uStack_10;
  
  puStack0000000000000008 = param_1;
  iStack0000000000000018 = param_3;
  iStack0000000000000010 = param_2;
  bStack0000000000000020 = param_4;
  while (&uStack_78 <= *(undefined8 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (iStack0000000000000018 == 0) {
    return;
  }
  *(int *)(iStack0000000000000018 + 0x498) = *(int *)(iStack0000000000000018 + 0x498) + 1;
  func_0x004b31a0();
  iVar3 = *(int *)(iStack0000000000000018 + 0x488);
  uVar1 = *(uint *)(iStack0000000000000018 + 0x480);
  if ((int)uVar1 < 0) {
    iVar3 = ((uVar1 & 0x7fffffffffffffff) >> 0x1e) + 0xdd7b17f80;
  }
  if ((iVar3 != 0) || (uVar2 = extraout_RCX, (uVar1 & 0x3fffffff) != 0)) {
    uStack_60 = extraout_RCX;
    iVar3 = func_0x004b2a40();
    if (iVar3 < _tx2_internal_config_SitRotateResendMS * 1000000) {
      return;
    }
    uVar2 = uStack_60;
  }
  iVar3 = iStack0000000000000018;
  *(undefined8 *)(iStack0000000000000018 + 0x480) = extraout_RAX;
  *(undefined8 *)(iStack0000000000000018 + 0x488) = extraout_RBX;
  if (_runtime_writeBarrier == 0) {
    *(undefined8 *)(iStack0000000000000018 + 0x490) = uVar2;
  }
  else {
    func_0x00464fa0();
  }
  uStack_40 = func_0x0040ab80(*(undefined8 *)(iVar3 + 0x50),*(undefined8 *)(iVar3 + 0x58));
  puStack_48 = &UNK_00c42c20;
  puStack_38 = &UNK_00c42460;
  puStack_30 = &runtime_staticuint64s + (uint)bStack0000000000000020 * 8;
  puStack_28 = &UNK_00c42460;
  puStack_20 = &runtime_staticuint64s + (uint)*(byte *)(iStack0000000000000018 + 0x5a9) * 8;
  uStack_10 = func_0x0040ab00(*(undefined8 *)(iStack0000000000000018 + 0x498));
  puStack_18 = &UNK_00c42360;
  auVar5 = func_0x004cc9c0(&UNK_00d51255,0x94,&puStack_48,4,4);
  func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
  if ((iStack0000000000000010 == 0) || (*(int *)(iStack0000000000000010 + 0x28) == 0)) {
    return;
  }
  uVar2 = *(undefined8 *)(iStack0000000000000018 + 0x98);
  uVar6 = *(undefined8 *)(iStack0000000000000018 + 0xa0);
  uVar7 = *(undefined8 *)(iStack0000000000000018 + 0xa8);
  dVar4 = (double)(sdword)*(char *)(iStack0000000000000018 + 0x5a9) * 0.0078125 * 3.141592653589793;
  uStack_78 = uVar6;
  uStack_70 = uVar7;
  func_0x007feb80(dVar4,*(undefined8 *)(iStack0000000000000018 + 0x5a0),0,
                  *(undefined8 *)(iStack0000000000000018 + 0x18),0,0,0x33);
  func_0x00978500(puStack0000000000000008,extraout_RAX_00,extraout_RBX_00,extraout_RCX_00,
                  iStack0000000000000010);
  uStack_68 = extraout_RAX_01;
  uStack_50 = func_0x0040ab00((dVar4 * 180.0) / 3.141592653589793);
  puStack_58 = &UNK_00c415a0;
  auVar5 = func_0x004cc9c0(&UNK_00d4a357,0x7f,&puStack_58,1,1);
  func_0x0096a500(puStack0000000000000008,uStack_68,extraout_RBX_01,extraout_RCX_01,
                  *(undefined8 *)(iStack0000000000000010 + 0x28),auVar5._0_8_,auVar5._8_8_,0,
                  extraout_R11,uVar2,uVar6,uVar7);
  return;
}

