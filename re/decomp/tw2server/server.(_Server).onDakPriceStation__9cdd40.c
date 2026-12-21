
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_9cdd40(undefined8 *param_1,int param_2,undefined8 param_3,int param_4,int param_5,
                undefined8 param_6,undefined4 param_7)

{
  char cVar1;
  undefined4 uVar2;
  undefined8 extraout_RAX;
  int iVar3;
  undefined8 *puVar4;
  undefined8 extraout_RCX;
  undefined8 uVar5;
  char extraout_BL;
  undefined8 extraout_RBX;
  int unaff_R14;
  undefined8 in_XMM15_Qb;
  undefined1 auVar6 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  int iStack0000000000000020;
  int iStack0000000000000028;
  undefined8 uStack_3a8;
  undefined1 auStack_328 [38];
  undefined1 uStack_302;
  char cStack_301;
  undefined4 uStack_300;
  undefined4 uStack_2fc;
  undefined8 uStack_2f8;
  undefined8 uStack_2f0;
  undefined8 uStack_2e8;
  uint uStack_2e0;
  uint uStack_2d8;
  uint uStack_2d0;
  undefined8 uStack_2c8;
  undefined8 uStack_2c0;
  undefined8 uStack_2b8;
  undefined *puStack_2b0;
  undefined8 uStack_2a8;
  undefined1 auStack_2a0 [8];
  undefined4 uStack_298;
  undefined4 uStack_294;
  undefined1 *puStack_290;
  undefined8 uStack_270;
  undefined8 uStack_268;
  undefined8 uStack_260;
  undefined1 auStack_1d8 [152];
  undefined8 uStack_140;
  undefined *puStack_a8;
  undefined8 uStack_a0;
  undefined *puStack_98;
  undefined8 uStack_90;
  undefined *puStack_88;
  undefined8 uStack_80;
  undefined *puStack_78;
  undefined8 uStack_70;
  undefined *puStack_68;
  undefined8 uStack_60;
  undefined *puStack_58;
  undefined8 uStack_50;
  undefined *puStack_48;
  undefined8 uStack_40;
  undefined *puStack_38;
  undefined8 uStack_30;
  undefined *puStack_28;
  undefined8 uStack_20;
  undefined *puStack_18;
  undefined8 uStack_10;
  
  puStack0000000000000008 = param_1;
  iStack0000000000000010 = param_2;
  iStack0000000000000028 = param_5;
  iStack0000000000000020 = param_4;
  while (uStack_298 = (undefined4)in_XMM15_Qb, auStack_328 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (iStack0000000000000028 < 0xc) {
    return;
  }
  uStack_2d0 = (uint)*(byte *)(iStack0000000000000020 + 4);
  uStack_2d8 = (uint)*(byte *)(iStack0000000000000020 + 5);
  uStack_2e0 = (uint)*(ushort *)(iStack0000000000000020 + 6);
  uStack_300 = *(undefined4 *)(iStack0000000000000020 + 8);
  uStack_2fc = param_7;
  uStack_2c8 = param_3;
  uStack_2a8 = func_0x0040ab00(param_3);
  puStack_2b0 = &UNK_00c42360;
  auVar6 = func_0x004cc9c0(&UNK_00cd0a6f,3,&puStack_2b0,1,1);
  uStack_2f8 = auVar6._8_8_;
  uStack_2c0 = auVar6._0_8_;
  func_0x00465619();
  func_0x007ddc00(uStack_2c8);
  uStack_140 = uStack_3a8;
  func_0x00465962();
  uStack_270 = uStack_140;
  cStack_301 = extraout_BL;
  func_0x00465962();
  if (cStack_301 == '\0') {
    uStack_268 = uStack_2c0;
    uStack_260 = uStack_2f8;
  }
  uStack_2f8 = uStack_260;
  uStack_2c0 = uStack_268;
  func_0x00523200();
  uStack_2f0 = extraout_RBX;
  uStack_2e8 = extraout_RAX;
  uStack_2b8 = extraout_RCX;
  cVar1 = func_0x009c9500(puStack0000000000000008,iStack0000000000000010,uStack_2c8);
  if (cVar1 == '\0') {
    cStack_301 = '\0';
  }
  else {
    iVar3 = func_0x00af7480(puStack0000000000000008,*(undefined8 *)(iStack0000000000000010 + 0xc0),
                            *(undefined8 *)(iStack0000000000000010 + 200));
    if (iVar3 == 0) {
      cStack_301 = '\0';
    }
    else {
      cStack_301 = *(int *)(iVar3 + 0x10) == 0;
      if ((bool)cStack_301) {
        uVar5 = 0;
      }
      else {
        uVar5 = *(undefined8 *)(*(int *)(iVar3 + 0x10) + 0xd0);
      }
      cStack_301 = func_0x009ce360(_tx2_internal_server_dakBids,uStack_2c8,
                                   *(undefined8 *)(iVar3 + 0x50),*(undefined8 *)(iVar3 + 0x58),uVar5
                                   ,uStack_300,uStack_2e8,uStack_2f0,uStack_2b8);
    }
  }
  func_0x00465614();
  uStack_a0 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                              *(undefined8 *)(iStack0000000000000010 + 200));
  puStack_a8 = &UNK_00c42c20;
  uStack_90 = func_0x0040ab80(uStack_2c0,uStack_2f8);
  puStack_98 = &UNK_00c42c20;
  uStack_80 = func_0x0040ab00(uStack_2c8);
  puStack_88 = &UNK_00c42360;
  uStack_70 = func_0x0040aa80(uStack_2fc);
  puStack_78 = &UNK_00c423e0;
  uStack_60 = func_0x0040ab00(uStack_2d0);
  puStack_68 = &UNK_00c42360;
  uStack_50 = func_0x0040ab00(uStack_2d8);
  puStack_58 = &UNK_00c42360;
  uStack_40 = func_0x0040ab00(uStack_2e0);
  puStack_48 = &UNK_00c42360;
  uStack_30 = func_0x0040ab00(uStack_300);
  puStack_38 = &UNK_00c42360;
  uStack_20 = func_0x0040ab00(iStack0000000000000028);
  puStack_28 = &UNK_00c42360;
  func_0x00465619();
  puStack_290 = auStack_1d8;
  uVar2 = func_0x0044fd20();
  _uStack_298 = CONCAT44(uVar2,uStack_298);
  uStack_302 = 1;
  puVar4 = (undefined8 *)func_0x0040ea80(&UNK_00c576e0,auStack_2a0,&uStack_302);
  puVar4[1] = 0x18;
  if (_runtime_writeBarrier == 0) {
    *puVar4 = &UNK_00cef9cc;
  }
  else {
    func_0x00464fc0();
  }
  uStack_302 = 0;
  puVar4 = (undefined8 *)func_0x0040ea80(&UNK_00c576e0,auStack_2a0,&uStack_302);
  puVar4[1] = 0x46;
  if (_runtime_writeBarrier == 0) {
    *puVar4 = &UNK_00d2049f;
  }
  else {
    func_0x00464fc0();
  }
  puVar4 = (undefined8 *)func_0x0040e400(&UNK_00c576e0,auStack_2a0,&cStack_301);
  uStack_10 = func_0x0040ab80(*puVar4,puVar4[1]);
  puStack_18 = &UNK_00c42c20;
  auVar6 = func_0x004cc9c0(&UNK_00d54422,0x9f,&puStack_a8,10,10);
  func_0x00530e00(*puStack0000000000000008,auVar6._0_8_,auVar6._8_8_);
  return;
}

